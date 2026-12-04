1800a0f70 push rbx
1800a0f72 push rdi
1800a0f73 push r13
1800a0f75 push r14
1800a0f77 sub rsp, 0xd18
1800a0f7e mov r13, qword ptr [rip + 0x393f2b]
1800a0f85 mov r14, r8
1800a0f88 mov ebx, edx
1800a0f8a mov edi, ecx
1800a0f8c test byte ptr [r13 + 0x854], 1
1800a0f94 jne 0x1800a0fe0
1800a0f96 call qword ptr [r13 + 0x18]
1800a0f9a cmp eax, 2
1800a0f9d je 0x1800a0fd9
1800a0f9f movzx eax, word ptr [rsp + 0xd60]
1800a0fa7 mov r9d, 0xc000
1800a0fad mov word ptr [rsp + 0xd68], ax
1800a0fb5 xor r8d, r8d
1800a0fb8 mov edx, ebx
1800a0fba mov dword ptr [rsp + 0xd60], 0xc000
1800a0fc5 mov ecx, edi
1800a0fc7 add rsp, 0xd18
1800a0fce pop r14
1800a0fd0 pop r13
1800a0fd2 pop rdi
1800a0fd3 pop rbx
1800a0fd4 jmp 0x1800a3b60
1800a0fd9 mov r13, qword ptr [rip + 0x393ed0]
1800a0fe0 movsx r8, word ptr [rsp + 0xd60]
1800a0fe9 test r8w, r8w
1800a0fed je 0x1800a11ab