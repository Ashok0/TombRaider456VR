18009bae0 mov qword ptr [rsp + 0x18], rbx
18009bae5 mov qword ptr [rsp + 0x20], rbp
18009baea push rsi
18009baeb sub rsp, 0x20
18009baef mov rsi, qword ptr [rip + 0x3993ba]
18009baf6 mov ebp, edx
18009baf8 mov rbx, rcx
18009bafb mov eax, dword ptr [rsi + 0x854]
18009bb01 and eax, 1
18009bb04 je 0x18009bb13
18009bb06 cmp dword ptr [rip + 0x2e0edf], 0
18009bb0d jne 0x18009bdba