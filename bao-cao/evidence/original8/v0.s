.data
msg_div_zero: .asciz "Runtime error: Divide by zero!\n"
.text
.globl main
main:
    addi s0, sp, -4
    li s1, 0
L0:
    j L1
L1:
    li t0, 1011
    slli t0, t0, 2
    sub sp, sp, t0
L2:
    mv t0, s1
    addi t0, t0, 5
    addi sp, sp, -4
    sw t0, 0(sp)
L3:
    li a7, 5
    ecall
    addi sp, sp, -4
    sw a0, 0(sp)
L4:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L5:
    mv t0, s1
    addi t0, t0, 4
    addi sp, sp, -4
    sw t0, 0(sp)
L6:
    li a7, 5
    ecall
    addi sp, sp, -4
    sw a0, 0(sp)
L7:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L8:
    mv t0, s1
    addi t0, t0, 6
    addi sp, sp, -4
    sw t0, 0(sp)
L9:
    li a7, 5
    ecall
    addi sp, sp, -4
    sw a0, 0(sp)
L10:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L11:
    mv t0, s1
    addi t0, t0, 1007
    addi sp, sp, -4
    sw t0, 0(sp)
L12:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L13:
    li t0, 0
    addi sp, sp, -4
    sw t0, 0(sp)
L14:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L15:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L16:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L17:
    mv t0, s1
    li t1, 5
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L18:
    li t0, 1
    addi sp, sp, -4
    sw t0, 0(sp)
L19:
    lw t1, 0(sp)
    lw t0, 4(sp)
    sub t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L20:
    lw t0, 4(sp)
    lw t1, 0(sp)
    addi sp, sp, 4
    ble t0, t1, LE_TRUE_20
    li t0, 0
    j LE_END_20
LE_TRUE_20:
    li t0, 1
LE_END_20:
    sw t0, 0(sp)
L21:
    lw t0, 0(sp)
    addi sp, sp, 4
    beq t0, zero, L88
L22:
    mv t0, s1
    addi t0, t0, 1008
    addi sp, sp, -4
    sw t0, 0(sp)
L23:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L24:
    li t0, 0
    addi sp, sp, -4
    sw t0, 0(sp)
L25:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L26:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L27:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L28:
    mv t0, s1
    li t1, 4
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L29:
    li t0, 1
    addi sp, sp, -4
    sw t0, 0(sp)
L30:
    lw t1, 0(sp)
    lw t0, 4(sp)
    sub t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L31:
    lw t0, 4(sp)
    lw t1, 0(sp)
    addi sp, sp, 4
    ble t0, t1, LE_TRUE_31
    li t0, 0
    j LE_END_31
LE_TRUE_31:
    li t0, 1
LE_END_31:
    sw t0, 0(sp)
L32:
    lw t0, 0(sp)
    addi sp, sp, 4
    beq t0, zero, L78
L33:
    mv t0, s1
    addi t0, t0, 1009
    addi sp, sp, -4
    sw t0, 0(sp)
L34:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L35:
    li t0, 0
    addi sp, sp, -4
    sw t0, 0(sp)
L36:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L37:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L38:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L39:
    mv t0, s1
    li t1, 6
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L40:
    li t0, 1
    addi sp, sp, -4
    sw t0, 0(sp)
L41:
    lw t1, 0(sp)
    lw t0, 4(sp)
    sub t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L42:
    lw t0, 4(sp)
    lw t1, 0(sp)
    addi sp, sp, 4
    ble t0, t1, LE_TRUE_42
    li t0, 0
    j LE_END_42
LE_TRUE_42:
    li t0, 1
LE_END_42:
    sw t0, 0(sp)
L43:
    lw t0, 0(sp)
    addi sp, sp, 4
    beq t0, zero, L68
L44:
    mv t0, s1
    addi t0, t0, 7
    addi sp, sp, -4
    sw t0, 0(sp)
L45:
    mv t0, s1
    li t1, 1007
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L46:
    li t0, 100
    addi sp, sp, -4
    sw t0, 0(sp)
L47:
    lw t1, 0(sp)
    lw t0, 4(sp)
    mul t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L48:
    lw t1, 0(sp)
    lw t0, 4(sp)
    add t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L49:
    mv t0, s1
    li t1, 1008
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L50:
    li t0, 10
    addi sp, sp, -4
    sw t0, 0(sp)
L51:
    lw t1, 0(sp)
    lw t0, 4(sp)
    mul t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L52:
    lw t1, 0(sp)
    lw t0, 4(sp)
    add t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L53:
    mv t0, s1
    li t1, 1009
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L54:
    li t0, 1
    addi sp, sp, -4
    sw t0, 0(sp)
L55:
    lw t1, 0(sp)
    lw t0, 4(sp)
    mul t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L56:
    lw t1, 0(sp)
    lw t0, 4(sp)
    add t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L57:
    li a7, 5
    ecall
    addi sp, sp, -4
    sw a0, 0(sp)
L58:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L59:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L60:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L61:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L62:
    li t0, 1
    addi sp, sp, -4
    sw t0, 0(sp)
L63:
    lw t1, 0(sp)
    lw t0, 4(sp)
    add t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L64:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L65:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L66:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L67:
    j L39
L68:
    li t0, 1
    slli t0, t0, 2
    add sp, sp, t0
L69:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L70:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L71:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L72:
    li t0, 1
    addi sp, sp, -4
    sw t0, 0(sp)
L73:
    lw t1, 0(sp)
    lw t0, 4(sp)
    add t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L74:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L75:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L76:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L77:
    j L28
L78:
    li t0, 1
    slli t0, t0, 2
    add sp, sp, t0
L79:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L80:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L81:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L82:
    li t0, 1
    addi sp, sp, -4
    sw t0, 0(sp)
L83:
    lw t1, 0(sp)
    lw t0, 4(sp)
    add t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L84:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L85:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L86:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L87:
    j L17
L88:
    li t0, 1
    slli t0, t0, 2
    add sp, sp, t0
L89:
    mv t0, s1
    addi t0, t0, 1010
    addi sp, sp, -4
    sw t0, 0(sp)
L90:
    li t0, 0
    addi sp, sp, -4
    sw t0, 0(sp)
L91:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L92:
    mv t0, s1
    addi t0, t0, 1007
    addi sp, sp, -4
    sw t0, 0(sp)
L93:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L94:
    li t0, 0
    addi sp, sp, -4
    sw t0, 0(sp)
L95:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L96:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L97:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L98:
    mv t0, s1
    li t1, 5
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L99:
    li t0, 1
    addi sp, sp, -4
    sw t0, 0(sp)
L100:
    lw t1, 0(sp)
    lw t0, 4(sp)
    sub t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L101:
    lw t0, 4(sp)
    lw t1, 0(sp)
    addi sp, sp, 4
    ble t0, t1, LE_TRUE_101
    li t0, 0
    j LE_END_101
LE_TRUE_101:
    li t0, 1
LE_END_101:
    sw t0, 0(sp)
L102:
    lw t0, 0(sp)
    addi sp, sp, 4
    beq t0, zero, L172
L103:
    mv t0, s1
    addi t0, t0, 1008
    addi sp, sp, -4
    sw t0, 0(sp)
L104:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L105:
    li t0, 0
    addi sp, sp, -4
    sw t0, 0(sp)
L106:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L107:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L108:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L109:
    mv t0, s1
    li t1, 4
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L110:
    li t0, 1
    addi sp, sp, -4
    sw t0, 0(sp)
L111:
    lw t1, 0(sp)
    lw t0, 4(sp)
    sub t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L112:
    lw t0, 4(sp)
    lw t1, 0(sp)
    addi sp, sp, 4
    ble t0, t1, LE_TRUE_112
    li t0, 0
    j LE_END_112
LE_TRUE_112:
    li t0, 1
LE_END_112:
    sw t0, 0(sp)
L113:
    lw t0, 0(sp)
    addi sp, sp, 4
    beq t0, zero, L162
L114:
    mv t0, s1
    addi t0, t0, 1009
    addi sp, sp, -4
    sw t0, 0(sp)
L115:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L116:
    li t0, 0
    addi sp, sp, -4
    sw t0, 0(sp)
L117:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L118:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L119:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L120:
    mv t0, s1
    li t1, 6
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L121:
    li t0, 1
    addi sp, sp, -4
    sw t0, 0(sp)
L122:
    lw t1, 0(sp)
    lw t0, 4(sp)
    sub t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L123:
    lw t0, 4(sp)
    lw t1, 0(sp)
    addi sp, sp, 4
    ble t0, t1, LE_TRUE_123
    li t0, 0
    j LE_END_123
LE_TRUE_123:
    li t0, 1
LE_END_123:
    sw t0, 0(sp)
L124:
    lw t0, 0(sp)
    addi sp, sp, 4
    beq t0, zero, L152
L125:
    mv t0, s1
    addi t0, t0, 1010
    addi sp, sp, -4
    sw t0, 0(sp)
L126:
    mv t0, s1
    li t1, 1010
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L127:
    mv t0, s1
    addi t0, t0, 7
    addi sp, sp, -4
    sw t0, 0(sp)
L128:
    mv t0, s1
    li t1, 1007
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L129:
    li t0, 100
    addi sp, sp, -4
    sw t0, 0(sp)
L130:
    lw t1, 0(sp)
    lw t0, 4(sp)
    mul t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L131:
    lw t1, 0(sp)
    lw t0, 4(sp)
    add t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L132:
    mv t0, s1
    li t1, 1008
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L133:
    li t0, 10
    addi sp, sp, -4
    sw t0, 0(sp)
L134:
    lw t1, 0(sp)
    lw t0, 4(sp)
    mul t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L135:
    lw t1, 0(sp)
    lw t0, 4(sp)
    add t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L136:
    mv t0, s1
    li t1, 1009
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L137:
    li t0, 1
    addi sp, sp, -4
    sw t0, 0(sp)
L138:
    lw t1, 0(sp)
    lw t0, 4(sp)
    mul t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L139:
    lw t1, 0(sp)
    lw t0, 4(sp)
    add t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L140:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L141:
    lw t1, 0(sp)
    lw t0, 4(sp)
    add t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L142:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L143:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L144:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L145:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L146:
    li t0, 1
    addi sp, sp, -4
    sw t0, 0(sp)
L147:
    lw t1, 0(sp)
    lw t0, 4(sp)
    add t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L148:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L149:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L150:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L151:
    j L120
L152:
    li t0, 1
    slli t0, t0, 2
    add sp, sp, t0
L153:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L154:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L155:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L156:
    li t0, 1
    addi sp, sp, -4
    sw t0, 0(sp)
L157:
    lw t1, 0(sp)
    lw t0, 4(sp)
    add t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L158:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L159:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L160:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L161:
    j L109
L162:
    li t0, 1
    slli t0, t0, 2
    add sp, sp, t0
L163:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L164:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L165:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L166:
    li t0, 1
    addi sp, sp, -4
    sw t0, 0(sp)
L167:
    lw t1, 0(sp)
    lw t0, 4(sp)
    add t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L168:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L169:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L170:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L171:
    j L98
L172:
    li t0, 1
    slli t0, t0, 2
    add sp, sp, t0
L173:
    mv t0, s1
    li t1, 1010
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L174:
    lw a0, 0(sp)
    li a7, 1
    ecall
    addi sp, sp, 4
L175:
    li a7, 10
    ecall

kpl_div_zero:
    la a0, msg_div_zero
    li a7, 4
    ecall
    li a7, 10
    ecall
