/* QNX trust note — must match the on-device dexopt binary (session 35). */
	.section .note,"a",%progbits
	.balign 4
	.long 4, 8, 3
	.asciz "QNX"
	.balign 4
	.long 0
	.long 0x00001000
	.section .text
