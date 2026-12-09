.thumb_func
popcount32:
movs r1, #0
movs r2, #0
lsrs r0, r0, #1
beq  end
loop:
adcs r1, r2
lsrs r0, r0, #1
bne  loop
end:
adcs r1, r2
movs r0, r1
bx lr
