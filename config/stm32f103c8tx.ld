/* Linker Script for STM32F103C8T6 (64KB Flash, 20KB SRAM) */


MEMORY
{
  FLASH (rx) : ORIGIN = 0x08000000, LENGTH = 64K
  SRAM (rwx) : ORIGIN = 0x20000000, LENGTH = 20K
}

_estack = ORIGIN(SRAM) + LENGTH(SRAM); /* أعلى عنوان للـ Stack (نهاية الـ SRAM) */
_Min_Stack_Size = 0x400; /* 1KB للحجم الأدنى للـ Stack */
_Min_Heap_Size = 0x200;  /* 512 بايت للحجم الأدنى للـ Heap */

/*
  تحديد المقاطع (Sections) وكيفية وضعها في الذاكرة
  ----------------------------------------------
*/
SECTIONS
{
  /* 1. مقطع متجه المقاطعات (Vector Table) والكود القابل للتنفيذ (.text) */
  .isr_vector :
  {
    . = ALIGN(4);
    KEEP(*(.isr_vector)) /* يجب الحفاظ على جدول المتجهات في البداية */
    . = ALIGN(4);
  } > FLASH

  .text :
  {
    . = ALIGN(4);
    *(.text)           /* الكود القابل للتنفيذ */
    *(.text*)          /* الكود القابل للتنفيذ (المقاطع الفرعية) */
    *(.rodata)         /* البيانات للقراءة فقط */
    *(.rodata*)
    . = ALIGN(4);
    _etext = .; /* نهاية مقطع الكود في الفلاش */
  } > FLASH

  /* 2. مقطع البيانات المهيئة (.data) */
  /*
    هذا المقطع يوضع في SRAM لكن بياناته الأولية (Initialization values)
    تُخزن في FLASH بعد نهاية الكود.
    _sdata: بداية مقطع البيانات في SRAM.
    _edata: نهاية مقطع البيانات في SRAM.
    _sidata: بداية قيم البيانات الأولية في FLASH (المصدر).
  */
  .data :
  {
    . = ALIGN(4);
    _sdata = .;
    *(.data)
    *(.data*)
    . = ALIGN(4);
    _edata = .;
  } > SRAM AT > FLASH
  /* AT > FLASH تعني "أثناء التحميل (Load) ضع البيانات في FLASH" */
  _sidata = LOADADDR(.data); /* الحصول على عنوان المصدر في FLASH */

  /* 3. مقطع البيانات غير المهيئة (.bss) */
  /*
    هذا المقطع يوضع في SRAM ولا يحتاج لقيم أولية (يجب تصفيره).
    _sbss: بداية مقطع البيانات غير المهيئة.
    _ebss: نهاية مقطع البيانات غير المهيئة.
  */
  .bss :
  {
    . = ALIGN(4);
    _sbss = .;
    __bss_start__ = _sbss; /* رمز إضافي للتوافقية */
    *(.bss)
    *(.bss*)
    *(COMMON)
    . = ALIGN(4);
    _ebss = .;
    __bss_end__ = _ebss;   /* رمز إضافي للتوافقية */
  } > SRAM

  /* 4. مقطع الكومة (Heap) */
  .heap :
  {
    . = ALIGN(4);
    _sbrk = .;
    _end = _sbrk;
    _eheap = . + _Min_Heap_Size;
    . = _eheap;
  } > SRAM

  /* 5. مقطع المكدس (Stack) */
  .stack (NOLOAD) :
  {
    . = ALIGN(4);
    _sstack = .;
    . = . + _Min_Stack_Size;
    . = ALIGN(4);
  } > SRAM
}

