SECTIONS
{
    HIDDEN(__romPos = 0);
    _gp = 0x3D0870;
    elf_header_ROM_START = __romPos;
    elf_header_VRAM = ADDR(.elf_header);
    .elf_header : AT(elf_header_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        elf_header_DATA_START = .;
        build/assets/elf_header.bin.o(.data);
        elf_header_DATA_END = .;
        elf_header_DATA_SIZE = ABSOLUTE(elf_header_DATA_END - elf_header_DATA_START);
    }
    __romPos += SIZEOF(.elf_header);
    elf_header_ROM_END = __romPos;
    elf_header_VRAM_END = .;

    main_ROM_START = __romPos;
    main_VRAM = ADDR(.main);
    .main 0x100000 : AT(main_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        main_TEXT_START = .;
        build/src/game.c.o(.text);
        build/asm/libs.s.o(.text);
        . = ALIGN(., 16);
        main_TEXT_END = .;
        main_TEXT_SIZE = ABSOLUTE(main_TEXT_END - main_TEXT_START);
        main_DATA_START = .;
        build/src/game.c.o(.data);
        build/asm/libs.s.o(.data);
        build/asm/data/data.data.s.o(.data);
        build/asm/data/sndata.data.s.o(.data);
        build/asm/data/lit4.data.s.o(.data);
        build/asm/data/sdata.data.s.o(.data);
        . = ALIGN(., 16);
        main_DATA_END = .;
        main_DATA_SIZE = ABSOLUTE(main_DATA_END - main_DATA_START);
        main_RODATA_START = .;
        build/src/game.c.o(.rodata);
        build/asm/libs.s.o(.rodata);
        build/asm/data/rodata.rodata.s.o(.rodata);
        . = ALIGN(., 16);
        main_RODATA_END = .;
        main_RODATA_SIZE = ABSOLUTE(main_RODATA_END - main_RODATA_START);
    }
    main_bss_VRAM = ADDR(.main_bss);
    .main_bss (NOLOAD) : SUBALIGN(16)
    {
        FILL(0x00000000);
        main_BSS_START = .;
        build/src/game.c.o(.bss);
        build/asm/libs.s.o(.bss);
        . = ALIGN(., 16);
        main_BSS_END = .;
        main_BSS_SIZE = ABSOLUTE(main_BSS_END - main_BSS_START);
    }
    __romPos += SIZEOF(.main);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    main_ROM_END = __romPos;
    main_VRAM_END = .;

    tail_ROM_START = __romPos;
    tail_VRAM = ADDR(.tail);
    .tail : AT(tail_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        tail_DATA_START = .;
        build/assets/tail.bin.o(.data);
        tail_DATA_END = .;
        tail_DATA_SIZE = ABSOLUTE(tail_DATA_END - tail_DATA_START);
    }
    __romPos += SIZEOF(.tail);
    tail_ROM_END = __romPos;
    tail_VRAM_END = .;

    /DISCARD/ :
    {
        *(*);
    }
}
