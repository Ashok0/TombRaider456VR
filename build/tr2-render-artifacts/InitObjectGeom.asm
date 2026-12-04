1800d1830 mov qword ptr [rsp + 0x10], rbx
1800d1835 push rdi
1800d1836 sub rsp, 0xb0
1800d183d mov rax, qword ptr [rip + 0x6d7bc]
1800d1844 xor rax, rsp
1800d1847 mov qword ptr [rsp + 0xa0], rax
1800d184f mov rax, qword ptr [rip + 0x36365a]
1800d1856 mov rbx, rcx
1800d1859 mov byte ptr [rcx + 0x60], 0
1800d185d cmp dword ptr [rax + 0xae4], 0
1800d1864 je 0x1800d18f2
1800d186a mov eax, dword ptr [rip + 0x5caa4]
1800d1870 lea rcx, [rsp + 0x20]
1800d1875 mov dword ptr [rsp + 0x20], eax
1800d1879 dec rcx
1800d187c movzx eax, word ptr [rip + 0x5ca95]
1800d1883 mov word ptr [rsp + 0x24], ax
1800d1888 nop dword ptr [rax + rax]
1800d1890 cmp byte ptr [rcx + 1], 0
1800d1894 lea rcx, [rcx + 1]
1800d1898 jne 0x1800d1890
1800d189a mov r8, qword ptr [rbx]
1800d189d xor edx, edx
1800d189f nop 
1800d18a0 movzx eax, byte ptr [r8 + rdx]
1800d18a5 mov byte ptr [rcx + rdx], al
1800d18a8 lea rdx, [rdx + 1]
1800d18ac test al, al
1800d18ae jne 0x1800d18a0
1800d18b0 lea rax, [rsp + 0x20]
1800d18b5 dec rax
1800d18b8 nop dword ptr [rax + rax]
1800d18c0 cmp byte ptr [rax + 1], 0
1800d18c4 lea rax, [rax + 1]
1800d18c8 jne 0x1800d18c0
1800d18ca movsd xmm0, qword ptr [rip + 0x5ca4e]
1800d18d2 lea rcx, [rsp + 0x20]
1800d18d7 mov rdx, rbx
1800d18da movsd qword ptr [rax], xmm0
1800d18de call 0x1800d0e70
1800d18e3 mov qword ptr [rbx + 0x10], rax
1800d18e7 test rax, rax
1800d18ea je 0x1800d18f2
1800d18ec mov byte ptr [rbx + 0x60], 1
1800d18f0 jmp 0x1800d196d
1800d18f2 mov eax, dword ptr [rip + 0x5ca1c]
1800d18f8 lea rcx, [rsp + 0x20]
1800d18fd mov dword ptr [rsp + 0x20], eax
1800d1901 dec rcx
1800d1904 movzx eax, word ptr [rip + 0x5ca0d]
1800d190b mov word ptr [rsp + 0x24], ax
1800d1910 cmp byte ptr [rcx + 1], 0
1800d1914 lea rcx, [rcx + 1]
1800d1918 jne 0x1800d1910
1800d191a mov r8, qword ptr [rbx]
1800d191d xor edx, edx
1800d191f nop 
1800d1920 movzx eax, byte ptr [r8 + rdx]
1800d1925 mov byte ptr [rcx + rdx], al
1800d1928 lea rdx, [rdx + 1]
1800d192c test al, al
1800d192e jne 0x1800d1920
1800d1930 lea rcx, [rsp + 0x20]
1800d1935 dec rcx
1800d1938 nop dword ptr [rax + rax]
1800d1940 cmp byte ptr [rcx + 1], 0
1800d1944 lea rcx, [rcx + 1]
1800d1948 jne 0x1800d1940
1800d194a mov eax, dword ptr [rip + 0x5c9d8]
1800d1950 mov rdx, rbx
1800d1953 mov dword ptr [rcx], eax
1800d1955 movzx eax, byte ptr [rip + 0x5c9d0]
1800d195c mov byte ptr [rcx + 4], al
1800d195f lea rcx, [rsp + 0x20]
1800d1964 call 0x1800cfb30
1800d1969 mov qword ptr [rbx + 0x10], rax
1800d196d mov rcx, qword ptr [rsp + 0xa0]
1800d1975 xor rcx, rsp
1800d1978 call 0x1800d3a30
1800d197d mov rbx, qword ptr [rsp + 0xc8]
1800d1985 add rsp, 0xb0
1800d198c pop rdi
1800d198d ret 