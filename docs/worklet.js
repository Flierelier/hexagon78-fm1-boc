/* Hexagon-78 AudioWorkletProcessor — runs exact C99 FM-1 DSP + 240x240 LCD in WebAssembly */

class Hexagon78Processor extends AudioWorkletProcessor {
  constructor() {
    super();
    this.ready = false;
    this.ex = null;
    this.mem = null;
    this.outLPtr = 0;
    this.outRPtr = 0;
    this.frameCounter = 0;
    this.brakeHeld = 0;

    this.port.onmessage = async (ev) => {
      const m = ev.data;
      if (m.type === 'init') {
        try {
          const { instance } = await WebAssembly.instantiate(m.wasmBytes, {});
          this.ex = instance.exports;
          this.mem = this.ex.memory;
          this.ex.wasm_init();
          this.outLPtr = this.ex.wasm_out_l();
          this.outRPtr = this.ex.wasm_out_r();
          this.ready = true;

          /* Read all 128 preset names directly from compiled WASM Flash table */
          const u8 = new Uint8Array(this.mem.buffer);
          const nPresets = this.ex.wasm_num_presets();
          const presets = [];
          for (let i = 0; i < nPresets; i++) {
            let ptr = this.ex.wasm_preset_name_ptr(i);
            let s = '';
            while (u8[ptr] !== 0) { s += String.fromCharCode(u8[ptr++]); }
            presets.push(s);
          }
          this.port.postMessage({ type: 'ready', presets });
          this.postLcdFrame(0.033);
        } catch (err) {
          this.port.postMessage({ type: 'error', message: String(err) });
        }
        return;
      }
      if (!this.ready) return;

      switch (m.type) {
        case 'noteOn':      this.ex.wasm_note_on(m.note, m.vel ?? 0.85); break;
        case 'noteOff':     this.ex.wasm_note_off(m.note); break;
        case 'keyOn': {
          const midi = this.ex.wasm_map_key(m.key);
          this.ex.wasm_note_on(midi, m.vel ?? 0.85);
          break;
        }
        case 'keyOff': {
          const midi = this.ex.wasm_map_key(m.key);
          this.ex.wasm_note_off(midi);
          break;
        }
        case 'panic':       this.ex.wasm_all_notes_off(); break;
        case 'cc':          this.ex.wasm_cc(m.cc, m.val); break;
        case 'pitchBend':   this.ex.wasm_pitch_bend(m.val); break;
        case 'preset':      this.ex.wasm_load_preset(m.idx); break;
        case 'presetDelta': this.ex.wasm_load_preset(this.ex.wasm_get_preset() + m.delta); break;
        case 'bank':        this.ex.wasm_select_bank(m.idx); break;
        case 'bankDelta': {
          const curBank = Math.floor(this.ex.wasm_get_preset() / 16);
          this.ex.wasm_select_bank((curBank + m.delta + 8) % 8);
          break;
        }
        case 'page':        this.ex.wasm_set_page(m.idx); break;
        case 'pageDelta':   this.ex.wasm_set_page(this.ex.wasm_get_page() + m.delta); break;
        case 'encTurn':     this.ex.wasm_encoder_turn(m.slot, m.delta); break;
        case 'paramNorm':   this.ex.wasm_set_param_norm(m.slot, m.norm); break;
        case 'random':      this.ex.wasm_randomize((m.seed >>> 0) || 0x19784201); break;
        case 'reload':      this.ex.wasm_reload_preset(); break;
        case 'brake':       this.brakeHeld = m.held ? 1 : 0; this.ex.wasm_set_brake(this.brakeHeld); break;
        case 'postRev':     this.ex.wasm_toggle_post_rev(); break;
        case 'octDelta':    this.ex.wasm_set_octave(this.ex.wasm_get_octave() + m.delta); break;
      }
    };
  }

  postLcdFrame(dt) {
    const ptr = this.ex.wasm_render_lcd(dt);
    const bytes = new Uint8ClampedArray(this.mem.buffer, ptr, 240 * 240 * 4);
    const copy = new Uint8ClampedArray(bytes);
    const norms = [
      this.ex.wasm_get_param_norm(0),
      this.ex.wasm_get_param_norm(1),
      this.ex.wasm_get_param_norm(2),
      this.ex.wasm_get_param_norm(3)
    ];
    this.port.postMessage({
      type: 'frame',
      rgba: copy.buffer,
      preset: this.ex.wasm_get_preset(),
      page: this.ex.wasm_get_page(),
      octave: this.ex.wasm_get_octave(),
      isRandom: this.ex.wasm_is_random(),
      brake: this.brakeHeld,
      norms
    }, [copy.buffer]);
  }

  process(_inputs, outputs) {
    const out = outputs[0];
    if (!out || out.length === 0) return true;
    const outL = out[0];
    const outR = out.length > 1 ? out[1] : out[0];
    const n = outL.length;

    if (!this.ready) {
      outL.fill(0);
      outR.fill(0);
      return true;
    }

    this.ex.wasm_process(n);
    const f32 = new Float32Array(this.mem.buffer);
    const offL = this.outLPtr >> 2;
    const offR = this.outRPtr >> 2;
    for (let i = 0; i < n; i++) {
      outL[i] = f32[offL + i];
      outR[i] = f32[offR + i];
    }

    /* Render 240x240 LCD at ~20 FPS (every 17 audio blocks @ 44.1kHz) */
    if (++this.frameCounter >= 17) {
      this.frameCounter = 0;
      this.postLcdFrame(0.05);
    }
    return true;
  }
}

registerProcessor('hexagon78-processor', Hexagon78Processor);
