section .data
f dd 1.0
i dd 255.0
section .text
bits 64
default rel
global imgCvtGrayInttoFloat
;imgCvtGrayInttoFloat(size, pixels, result)
imgCvtGrayInttoFloat:
	;rcx = int size
	;rdx = pointer to address of pixel array
	;r8 = pointer to address of result array
	
	L1:
		mov eax, [rdx] ;pixel array
		
		;xmm1 = 1/255
		movss xmm1, [f]
		divss xmm1, [i] 
		
		;convert int pixel to float
		cvtsi2ss xmm0, rax
		;result = pixel * (1/255)
		mulss xmm0, xmm1
		movss [r8], xmm0
		
		add rdx, 4 ;move to next pixel input
		add r8, 4 ;move to next pixel output
		
		loop L1
		
	ret
		
	