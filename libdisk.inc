
;;; libdisk.inc - LBA functions library
;;; Intended usage: 16-bit Real Mode / Intel assembly syntax

;; libdisk_verifsup: Verify support for LBA disk access functions
;; Input: DL
;; Output: CF - set: unsupported; unset: supported
;; Definitively clobbered: AH, BX, CX, DH
libdisk_verifsup:
    mov ah, 0x41
    mov bx, 0x55aa
    int 0x13
    jc .exit ; NOTE: exit if carry flag set by BIOS, meaning that LBA disk access is explicitly not supported
    cmp bx, 0xaa55 ; SAFETY: Checks if BX is 0xaa55 as required
    stc
    jne .exit ; NOTE: calling clc after this is dead code, the note after this proves it
    test cx, 1 ; NOTE: test always clears CF, we use this to our advantage to avoid redundantly clearing CF again and to save bytes
    jnz .exit
    stc
.exit:
    ret

;; libdisk_rwfunc: Read (or write) using LBA
;; Input: DL, AH (0x42: read, 0x43: write), DS:SI (DAP)
;; Output: CF - set: fail; unset: success
;; Definitively clobbered: AX
libdisk_rwfunc:
    xor al, al ; NOTE: this library does not implement rw with verify (NOTE 2: xor al, al is smaller than mov al, 0)
    int 0x13
    ret
