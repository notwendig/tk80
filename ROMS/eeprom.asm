

	include "tk-80.inc"
	aseg
	org 300h

mloop:  lxi	h,DISP

loop:
		inr	m
		push hl
		call SEGCG
		mvi   b,0ffh
dly:    dcr	b
		jnz dly
		pop  hl
		mov  a,m
		ora a
		jnz loop

		inr  l
		mvi  a,0f8h
		cmp  l
		jnz loop
		jp mloop

	end mloop
