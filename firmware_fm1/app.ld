/* SPDX-License-Identifier: MPL-2.0
 * Hexagon-78 ULTIMATE — M-VAVE FM-1 (AC791N / WL82) Linker Script
 * Exact FM-1 SRAM & XIP Flash layout verified against felucca-bsp:
 *   XIP     : 567.9 KiB Flash app slot (code + 64 presets in .rodata)
 *   RAMTEXT :  24.0 KiB SRAM (flash driver, runs while flash is busy)
 *   RAM     :  72.0 KiB SRAM (.data + .bss: LUTs, DMA buffers, small state)
 *   POOL    : 360.0 KiB SRAM (.pool: boc_synth_t ~191 KB + fm1_lcd_t ~112.5 KB = ~304 KB)
 *   NOINIT  :  15.3 KiB SRAM (boot-loop guard & crash context)
 */
MEMORY
{
    XIP     (rx)  : ORIGIN = 0x02000120, LENGTH = 0x8DFBC
    RAMTEXT (rwx) : ORIGIN = 0x01C00000, LENGTH = 0x6000
    RAM     (rwx) : ORIGIN = 0x01C08000, LENGTH = 72K
    POOL    (rw)  : ORIGIN = 0x01C1A000, LENGTH = 0x5A000
    NOINIT  (rw)  : ORIGIN = 0x01C7C000, LENGTH = 0x3D50
}
SECTIONS
{
    .text : { KEEP(*(.text.crt0)) *(.text*) *(.rodata*) . = ALIGN(4); _etext = .; } > XIP
    .ram_text : { _rt_start = .; KEEP(*(.ram_text*))
                  . = ALIGN(4); _c1_start = .; KEEP(*(.c1_text*)) . = ALIGN(4); _c1_end = .;
                  _rt_end = .; } > RAMTEXT AT > XIP
    _rt_load = LOADADDR(.ram_text);
    .data : { . = ALIGN(4); _data_start = .; *(.data*) *(.sdata*) . = ALIGN(4); _data_end = .; } > RAM AT > XIP
    _data_load = LOADADDR(.data);
    .bss (NOLOAD) : { _bss_start = .; *(.bss*) *(.sbss*) *(COMMON) . = ALIGN(4); _bss_end = .; } > RAM
    .pool (NOLOAD) : { _pool_start = .; *(.pool*) . = ALIGN(4); _pool_end = .; } > POOL
    .noinit (NOLOAD) : { *(.noinit*) } > NOINIT
    _guard0 = 0x01C74000; _ustack_lo = 0x01C74100; _ustack_top = 0x01C7A000;
    _guard1 = 0x01C7A000; _sstack_lo = 0x01C7A100; _sstack_top = 0x01C7C000;
    /DISCARD/ : { *(.comment) *(.note*) }
}
