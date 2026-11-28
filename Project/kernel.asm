
section .text
bits 64
default rel


global computeAsm

computeAsm:
	push rbp
	mov rbp, rsp
	add rbp, 16

	; rcx -> contains 1st parameter (z)
	; rdx -> contains 2nd parameter (x1)
	; r8  -> contains 3rd parameter (x2)
	; r9  -> contains 4th paramter  (y1)
	; rbp + 32 -> contains 5th paramter (y2)
	; rbp + 40 -> contains n

	mov r10, [rbp + 32]
	mov r11, [rbp + 40]; upper bound
	mov rax, 0		   ; counter

	cmp r11, 0
	je finish

loop:
	movsd xmm0, [rdx + rax*8] 
	movsd xmm1, [r8  + rax*8]
	movsd xmm2, [r9  + rax*8]
	movsd xmm3, [r10 + rax*8]

	subsd xmm1, xmm0
	subsd xmm3, xmm2

	mulsd xmm1, xmm1
	mulsd xmm3, xmm3

	movsd xmm0, xmm1
	addsd xmm0, xmm3

	sqrtsd xmm0, xmm0
	movsd [rcx + rax*8], xmm0
	
	inc rax
	cmp rax, r11
	jne loop

finish: 
	pop rbp
	ret