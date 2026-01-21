          global    _start
          global    _analyzer_mmap
          global    _analyzer_munmap

          section   .text

_analyzer_mmap:                            ; expected inputs: addr (rdi), len (rsi), flags (r10)
          mov       rdx, 7                 ; PROT_READ | PROT_WRITE | PROT_EXEC
          mov       r8, -1                 ; fd unused
          mov       r9,  0                 ; offset unused
          mov       rax, 9                 ; sys_mmap
          syscall
          int3                             ; rax = mapped addr (success), or -errno (fail)
          
_analyzer_munmap:                          ; expected inputs: addr (rdi), len (rsi)
          xor       rax, rax
          mov       rax, 11                ; sys_munmap
          syscall
          int3                             ; rax = 0 (success), or -errno (fail)

_start:   mov       rax, 39                ; sys_getpid
          syscall
          mov       r14, _analyzer_mmap    ; pass function symbol to parent
          mov       r15, _analyzer_munmap  ; pass function symbol to parent
          mov       rdi, rax               ; rdi = pid
          mov       rsi, 19                ; rsi = SIGSTOP
          mov       rax, 62                ; sys_kill
          syscall
          int3                             ; 16 byte long insertion location for fuzzed instructions:
          int3                             ; parent will run child until it hits these interrupts,
          int3                             ; then insert new instructions here
          int3
          int3
          int3
          int3
          int3
          int3
          int3
          int3
          int3
          int3
          int3
          int3
          int3

