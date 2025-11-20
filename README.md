[Download Exercise 1](doc/exer.1.pdf)

جمع دو عدد ۱۲۸ بیتی در حافظه

شرح مسئله:
هدف نوشتن برنامه‌ای است که دو عدد ۱۲۸ بیتی (۱۶ بایتی) که به صورت متوالی در حافظه ذخیره شده‌اند، جمع کند و حاصل را در آدرس بعدی ذخیره نماید.

عدد اول: 0x00000000FFFFFFFF

عدد دوم: 0x000000010000000F

نتیجه: 0x000000010000001F

نکته: در سیستم‌های عامل مدرن مثل لینوکس، این آدرس‌ها در فضای کرنل هستند و برنامه‌های کاربر معمولاً به آن‌ها دسترسی ندارند. بنابراین مسئله بیشتر برای تمرین در محیط‌های شبیه‌سازی یا اسمبلی سطح پایین طراحی شده است.

مراحل حل مسئله

ساختار حافظه:
هر عدد ۱۲۸ بیتی به دو بخش ۶۴ بیتی تقسیم می‌شود: قسمت پایین (Low) و قسمت بالا (High).

[A_low][A_high][B_low][B_high][Result_low][Result_high]


خواندن مقادیر:

قسمت پایین و بالا از عدد اول (A)

قسمت پایین و بالا از عدد دوم (B)

انجام جمع:

جمع قسمت پایین: Result_low = A_low + B_low

جمع قسمت بالا با توجه به carry: Result_high = A_high + B_high + carry

ذخیره نتیجه:

ذخیره Result_low و Result_high به صورت متوالی در آدرس نتیجه

#### Run Code:

```
gcc -o add128_userbuf add128_userbuf.c

./add128_userbuf
```

### NASM 64-bit – 128-bit Addition:

```
BITS 64
global _start

section .data
    ; simulate memory: [A:16][B:16][R:16]
    buffer: times 48 db 0

    ; Example values: little endian
    ; A = 0x0000000000000001_0123456789abcdef
    A_val: dq 0x0123456789abcdef, 0x0000000000000001
    ; B = 0x0000000000000000_fedcba9876543210
    B_val: dq 0xfedcba9876543210, 0x0000000000000000

section .text
_start:
    ; copy A_val and B_val to buffer
    lea rdi, [buffer]       ; dest
    lea rsi, [A_val]        ; src A
    mov rcx, 16/8           ; 2 qwords
    rep movsq

    lea rdi, [buffer+16]    ; dest B
    lea rsi, [B_val]        ; src B
    mov rcx, 16/8
    rep movsq

    ; load A
    mov rax, [buffer]       ; A low
    mov rbx, [buffer+8]     ; A high

    ; load B
    mov rcx, [buffer+16]    ; B low
    mov rdx, [buffer+24]    ; B high

    ; add low part
    add rax, rcx
    ; add high part with carry
    adc rbx, rdx

    ; store result in buffer+32
    mov [buffer+32], rax
    mov [buffer+40], rbx

    ; exit
    mov rax, 60             ; syscall: exit
    xor rdi, rdi
    syscall

```