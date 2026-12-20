PUSH 0
POP RBX
PUSH 0
POP RDX


PUSH 1
// подготовка к новому вызову

// RBX становится RDX, RDX cмещается на размер текущего фрейма (т к начали новый)

// далее до call код верный
; from TranslateInstructs in COMA
PUSH RBX
PUSH 0 ; push curr_param_num
ADD
POP RDX
POP [RDX] ; write param to RDX

PUSH RDX
PUSH 0
SUB ; return RDX to curr_frame
POP RDX

CALL :fact
OUT
HLT

:fact
; from TranslateFuncs in NAME
PUSH RDX
PUSH 0
ADD
POP RDX
PUSH [RBX] ; write local to [RBX]????

PUSH 0
JE :ENDIF_0

; from TranslateFuncs in NAME
PUSH RDX
PUSH 0
ADD
POP RDX
PUSH [RBX] ; write local to [RBX]????

PUSH 1
SUB

// подготовка к новому вызову
; from TranslateFuncs in COMA
POP [RDX]
PUSH RDX
PUSH 2 ; move RDX back to old frame
SUB
POP RDX

; from TranslateFuncs
PUSH RBX
PUSH 2 ; move RBX to new frame before call
ADD
POP RBX
PUSH RBX
POP RDX ; move RDX to new frame

CALL :fact
PUSH RBX
PUSH 2 ; move RBX and RDX back to old frame
SUB
POP RBX
PUSH RBX
POP RDX

; from TranslateFuncs in NAME
PUSH RDX
PUSH 0
ADD
POP RDX
PUSH [RBX] ; write local to [RBX]????

PUSH 1
SUB
; from TranslateFuncs in COMA
POP [RDX]
PUSH RDX
PUSH 2 ; move RDX back to old frame
SUB
POP RDX

; from TranslateFuncs in COMA
POP [RDX]
PUSH RDX
PUSH 2 ; move RDX back to old frame
SUB
POP RDX

; from TranslateFuncs in ASSIGN
PUSH RBX
PUSH 1
ADD
POP RBX
POP [RBX] ; write Local to [RBX]????
PUSH RBX
PUSH 1
SUB
POP RBX

; from TranslateFuncs in NAME
PUSH RDX
PUSH 0
ADD
POP RDX
PUSH [RBX] ; write local to [RBX]????

; from TranslateFuncs in NAME
PUSH RDX
PUSH 1
ADD
POP RDX
PUSH [RBX] ; write local to [RBX]????

MUL
POP RAX
RET

:ENDIF_0

PUSH 1
POP RAX
RET

