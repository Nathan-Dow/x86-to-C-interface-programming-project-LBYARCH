
section .text
bits 64
default rel


global compute

compute:
	push rbp
	mov rbp, rsp
	add rbp, 16

	; rcx -> contains 1st parameter (z)
	; rdx -> contains 2nd parameter (x1)
	; r8  -> contains 3rd parameter (x2)
	; r9  -> contains 4th paramter  (y1)
	; rbp + 32 -> contains 5th paramter (y2)

	mov r10, [rbp + 32]
	; move to floats first value

	movsd xmm0, [rdx] 
	movsd xmm1, [r8]
	movsd xmm2, [r9]
	movsd xmm3, [r10]

	subsd xmm1, xmm0
	subsd xmm3, xmm2

	mulsd xmm1, xmm1
	mulsd xmm3, xmm3

	movsd xmm0, xmm1
	addsd xmm0, xmm3

	sqrtsd xmm0, xmm0
	movsd [rcx], xmm0

	pop rbp
	ret