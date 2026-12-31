/* 
 * @copyright (c) 2008, Hedspi, Hanoi University of Technology
 * @author Huu-Duc Nguyen
 * @version 1.0
 */

#include <stdio.h>
#include "reader.h"
#include "codegen.h"  
#include <string.h> // Sử dụng strrchr() và strcmp()

#define CODE_SIZE 10000
extern SymTab* symtab;

extern Object* readiFunction;
extern Object* readcFunction;
extern Object* writeiProcedure;
extern Object* writecProcedure;
extern Object* writelnProcedure;

CodeBlock* codeBlock;

int computeNestedLevel(Scope* scope) {
  int level = 0;
  Scope* tmp = symtab->currentScope;
  while (tmp != scope) {
    tmp = tmp->outer;
    level ++;
  }
  return level;
}

void genVariableAddress(Object* var) {
  int level = computeNestedLevel(VARIABLE_SCOPE(var));
  int offset = VARIABLE_OFFSET(var);
  genLA(level, offset);
}

void genVariableValue(Object* var) {
  int level = computeNestedLevel(VARIABLE_SCOPE(var));
  int offset = VARIABLE_OFFSET(var);
  genLV(level, offset);
}

void genParameterAddress(Object* param) {
  int level = computeNestedLevel(PARAMETER_SCOPE(param));
  int offset = PARAMETER_OFFSET(param);
  genLA(level, offset);
}

void genParameterValue(Object* param) {
  int level = computeNestedLevel(PARAMETER_SCOPE(param));
  int offset = PARAMETER_OFFSET(param);
  genLV(level, offset);
}

void genReturnValueAddress(Object* func) {
  int level = computeNestedLevel(FUNCTION_SCOPE(func));
  int offset = RETURN_VALUE_OFFSET;
  genLA(level, offset);
}

void genReturnValueValue(Object* func) {
  int level = computeNestedLevel(FUNCTION_SCOPE(func));
  int offset = RETURN_VALUE_OFFSET;
  genLV(level, offset);
}

void genPredefinedProcedureCall(Object* proc) {
  if (proc == writeiProcedure)
    genWRI();
  else if (proc == writecProcedure)
    genWRC();
  else if (proc == writelnProcedure)
    genWLN();
}

void genProcedureCall(Object* proc) {
  int level = computeNestedLevel(proc->procAttrs->scope->outer);
  genCALL(level, proc->procAttrs->codeAddress);
}

void genPredefinedFunctionCall(Object* func) {
  if (func == readiFunction)
    genRI();
  else if (func == readcFunction)
    genRC();
}

void genFunctionCall(Object* func) {
  int level = computeNestedLevel(func->funcAttrs->scope->outer);
  genCALL(level, func->funcAttrs->codeAddress);
}

void genLA(int level, int offset) {
  emitLA(codeBlock, level, offset);
}

void genLV(int level, int offset) {
  emitLV(codeBlock, level, offset);
}

void genLC(WORD constant) {
  emitLC(codeBlock, constant);
}

void genLI(void) {
  emitLI(codeBlock);
}

void genINT(int delta) {
  emitINT(codeBlock,delta);
}

void genDCT(int delta) {
  emitDCT(codeBlock,delta);
}

Instruction* genJ(CodeAddress label) {
  Instruction* inst = codeBlock->code + codeBlock->codeSize;
  emitJ(codeBlock,label);
  return inst;
}

Instruction* genFJ(CodeAddress label) {
  Instruction* inst = codeBlock->code + codeBlock->codeSize;
  emitFJ(codeBlock, label);
  return inst;
}

void genHL(void) {
  emitHL(codeBlock);
}

void genST(void) {
  emitST(codeBlock);
}

void genCALL(int level, CodeAddress label) {
  emitCALL(codeBlock, level, label);
}

void genEP(void) {
  emitEP(codeBlock);
}

void genEF(void) {
  emitEF(codeBlock);
}

void genRC(void) {
  emitRC(codeBlock);
}

void genRI(void) {
  emitRI(codeBlock);
}

void genWRC(void) {
  emitWRC(codeBlock);
}

void genWRI(void) {
  emitWRI(codeBlock);
}

void genWLN(void) {
  emitWLN(codeBlock);
}

void genAD(void) {
  emitAD(codeBlock);
}

void genSB(void) {
  emitSB(codeBlock);
}

void genML(void) {
  emitML(codeBlock);
}

void genDV(void) {
  emitDV(codeBlock);
}

void genNEG(void) {
  emitNEG(codeBlock);
}

void genCV(void) {
  emitCV(codeBlock);
}

void genEQ(void) {
  emitEQ(codeBlock);
}

void genNE(void) {
  emitNE(codeBlock);
}

void genGT(void) {
  emitGT(codeBlock);
}

void genGE(void) {
  emitGE(codeBlock);
}

void genLT(void) {
  emitLT(codeBlock);
}

void genLE(void) {
  emitLE(codeBlock);
}

void updateJ(Instruction* jmp, CodeAddress label) {
  jmp->q = label;
}

void updateFJ(Instruction* jmp, CodeAddress label) {
  jmp->q = label;
}

CodeAddress getCurrentCodeAddress(void) {
  return codeBlock->codeSize;
}

int isPredefinedFunction(Object* func) {
  return ((func == readiFunction) || (func == readcFunction));
}

int isPredefinedProcedure(Object* proc) {
  return ((proc == writeiProcedure) || (proc == writecProcedure) || (proc == writelnProcedure));
}

void initCodeBuffer(void) {
  codeBlock = createCodeBlock(CODE_SIZE);
}

void printCodeBuffer(void) {
  printCodeBlock(codeBlock);
}

void cleanCodeBuffer(void) {
  freeCodeBlock(codeBlock);
}

/**
 * Sinh mã RISC-V để tìm chỉ số bắt đầu của frame
 * thuộc phạm vi cần truy cập.
 *
 * Kết quả được lưu trong thanh ghi t0.
 */

static void emitRiscVBase(FILE* f, int level) {
    int k;

    // Bắt đầu từ frame hiện tại
    fprintf(f, "    mv t0, s1\n");

    // Đi qua các Static Link để tìm frame bên ngoài
    for (k = 0; k < level; k++) {

        // Tính vị trí của Static Link
        fprintf(f, "    addi t1, t0, %d\n", 
                STATIC_LINK_OFFSET); // Tính chỉ số WORD của Static Link trong frame

        // Chuyển chỉ số WORD sang địa chỉ byte
        fprintf(f, "    slli t1, t1, 2\n");
        fprintf(f, "    sub t1, s0, t1\n");

        // Đọc Static Link
        fprintf(f, "    lw t0, 0(t1)\n"); 
    }
}

/** 
 * Sinh mã RISC-V để lưu mã vào file
 */

 static int saveRiscVCode(CodeBlock* block, FILE* f) {

    int i;

    // Khai báo vùng dữ liệu
    fprintf(f, ".data\n");
    fprintf(f, "msg_div_zero: .asciz \"Runtime error: Divide by zero!\\n\"\n");

    // Khai báo vùng mã lệnh
    fprintf(f, ".text\n");
    fprintf(f, ".globl main\n");
    fprintf(f, "main:\n");

    // Khởi tạo mốc địa chỉ và Base
    fprintf(f, "    addi s0, sp, -4\n");  // Lưu địa chỉ byte của frame hiện tại vào s0
    fprintf(f, "    li s1, 0\n");         // Lưu chỉ số WORD của frame hiện tại vào s1

    // Duyệt lần lượt từng Instruction
    for (i = 0; i < block->codeSize; i++) {

        Instruction* inst = &block->code[i];

        // Tạo nhãn cho mỗi lệnh KPL
        fprintf(f, "L%d:\n", i);

        switch (inst->op) {

            case OP_LC: // Ghi hằng số vào stack 
                fprintf(f, "    li t0, %d\n", inst->q);
                fprintf(f, "    addi sp, sp, -4\n");
                fprintf(f, "    sw t0, 0(sp)\n");
                break;

            case OP_AD: // Cộng
                fprintf(f, "    lw t1, 0(sp)\n");
                fprintf(f, "    lw t0, 4(sp)\n");
                fprintf(f, "    add t0, t0, t1\n");
                fprintf(f, "    addi sp, sp, 4\n");
                fprintf(f, "    sw t0, 0(sp)\n");
                break;

            case OP_ML: // Nhân
                fprintf(f, "    lw t1, 0(sp)\n");
                fprintf(f, "    lw t0, 4(sp)\n");
                fprintf(f, "    mul t0, t0, t1\n");
                fprintf(f, "    addi sp, sp, 4\n");
                fprintf(f, "    sw t0, 0(sp)\n");
                break;

            case OP_WRI: // Ghi số nguyên ra màn hình
                fprintf(f, "    lw a0, 0(sp)\n");
                fprintf(f, "    li a7, 1\n");
                fprintf(f, "    ecall\n");
                fprintf(f, "    addi sp, sp, 4\n");
                break;

            case OP_HL: // Dừng chương trình
                fprintf(f, "    li a7, 10\n");
                fprintf(f, "    ecall\n");
                break;

            case OP_J: // Nhảy không điều kiện
                fprintf(f, "    j L%d\n", inst->q);
                break;

            case OP_INT: // Cấp phát bộ nhớ tạm
                fprintf(f, "    li t0, %d\n", inst->q);
                fprintf(f, "    slli t0, t0, 2\n");
                fprintf(f, "    sub sp, sp, t0\n");
                break;

            case OP_SB:   // Trừ
                fprintf(f, "    lw t1, 0(sp)\n");
                fprintf(f, "    lw t0, 4(sp)\n");
                fprintf(f, "    sub t0, t0, t1\n");
                fprintf(f, "    addi sp, sp, 4\n");
                fprintf(f, "    sw t0, 0(sp)\n");
                 break;

            case OP_NEG: // Đổi dấu
                fprintf(f, "    lw t0, 0(sp)\n");
                fprintf(f, "    neg t0, t0\n"); //sub t0, zero, t0
                fprintf(f, "    sw t0, 0(sp)\n");
                break;

            case OP_DV: // Chia nguyên
                fprintf(f, "    lw t1, 0(sp)\n");
                fprintf(f, "    lw t0, 4(sp)\n");
                fprintf(f, "    bne t1, zero, DIV_OK_%d\n", i); // Kiểm tra chia cho 0; bne: branch if not equal
                fprintf(f, "    j kpl_div_zero\n"); // Nhảy đến nhãn xử lý chia cho 0
                fprintf(f, "DIV_OK_%d:\n", i); // Hợp lệ thì thực hiện chia
                fprintf(f, "    div t0, t0, t1\n");
                fprintf(f, "    addi sp, sp, 4\n");
                fprintf(f, "    sw t0, 0(sp)\n");
                  break;

            //OPCODE nhập xuất 
            case OP_WRC: // Ghi ký tự ra màn hình
                fprintf(f, "    lw a0, 0(sp)\n");
                fprintf(f, "    li a7, 11\n");
                fprintf(f, "    ecall\n");
                fprintf(f, "    addi sp, sp, 4\n");
                break;
              
            case OP_WLN: // Xuống dòng
                fprintf(f, "    li a0, 10\n"); // Mã ASCII của ký tự xuống dòng là 10
                fprintf(f, "    li a7, 11\n");
                fprintf(f, "    ecall\n");
                break;

            case OP_RI: // Đọc số nguyên từ bàn phím
                fprintf(f, "    li a7, 5\n");
                fprintf(f, "    ecall\n");
                fprintf(f, "    addi sp, sp, -4\n");
                fprintf(f, "    sw a0, 0(sp)\n");
                break;

            case OP_RC: // Đọc ký tự từ bàn phím
                fprintf(f, "    li a7, 12\n");
                fprintf(f, "    ecall\n");
                fprintf(f, "    addi sp, sp, -4\n");
                fprintf(f, "    sw a0, 0(sp)\n");
                break;

            case OP_DCT: // Thu hồi bộ nhớ tạm, ngược lại với OP_INT, ta cần cộng sp lên để giải phóng bộ nhớ tạm (Bản chất là di chuyển con trỏ stack pointer lên trên, vì stack trong RISC-V tăng về phía địa chỉ thấp hơn)
                fprintf(f, "    li t0, %d\n", inst->q);
                fprintf(f, "    slli t0, t0, 2\n");
                fprintf(f, "    add sp, sp, t0\n");
                break;
            
            case OP_CV: // Sao chép giá trị trên đỉnh stack sang ô nhớ tiếp theo
                fprintf(f, "    lw t0, 0(sp)\n");
                fprintf(f, "    addi sp, sp, -4\n");
                fprintf(f, "    sw t0, 0(sp)\n");
                break;
            

            //OPCODE tải, lưu trữ dữ liệu 
            case OP_LA: // Load Address
              // tìm chỉ số bắt đầu của frame thuộc phạm vi cần truy cập: base(p) và lưu vào t0
                emitRiscVBase(f, inst->p);

              // Cộng offset để tìm địa chỉ của biến: base(p) + q và lưu vào t0
                fprintf(f, "    addi t0, t0, %d\n", inst->q); 

              // Push địa chỉ của biến vào stack
                fprintf(f, "    addi sp, sp, -4\n"); // t++
                fprintf(f, "    sw t0, 0(sp)\n");  // stack[t] = t0
                break;

            case OP_LV: // Load Value: // t++; s[t] := s[base(p) + q]
              // Tìm frame chứa biến
                emitRiscVBase(f, inst->p);

              // Tính địa chỉ logic của biến
                fprintf(f, "    li t1, %d\n", inst->q); // t1 = q
                fprintf(f, "    add t0, t0, t1\n"); // t0 = base(p) + q

              // Chuyển địa chỉ logic sang địa chỉ byte
                fprintf(f, "    slli t0, t0, 2\n"); // t0 = (base(p) + q) * 4
                fprintf(f, "    sub t0, s0, t0\n"); // t0 = s0 - (base(p) + q) * 4

              // Đọc giá trị của biến
                fprintf(f, "    lw t0, 0(t0)\n"); // t0 = s[base(p) + q]

              // PUSH giá trị lên stack
                fprintf(f, "    addi sp, sp, -4\n"); // t++
                fprintf(f, "    sw t0, 0(sp)\n"); // stack[t] = t0
                break;
              
            case OP_LI: //Load Indirect: s[t] := s[s[t]]
                // Đọc địa chỉ logic từ đỉnh stack
                fprintf(f, "    lw t0, 0(sp)\n"); // t0 = s[t]

                // Chuyển địa chỉ logic sang địa chỉ byte
                fprintf(f, "    slli t0, t0, 2\n"); // t0 = s[t] * 4
                fprintf(f, "    sub t0, s0, t0\n"); // t0 = s0 - s[t] * 4

                // Đọc giá trị từ địa chỉ logic
                fprintf(f, "    lw t0, 0(t0)\n"); // t0 = s[s[t]]

                // Thay thế địa chỉ logic trên đỉnh stack bằng giá trị đọc được
                fprintf(f, "    sw t0, 0(sp)\n"); // stack[t] = s[s[t]]
                break;  

            case OP_ST: // Store: s[s[t-1]] := s[t]; t := t - 2
                // Đọc giá trị (ví dụ 200) từ đỉnh stack
                fprintf(f, "    lw t0, 0(sp)\n"); // t0 = s[t]

                // Đọc địa chỉ (ví dụ 4) từ stack[t-1] để lưu giá trị vào biến
                fprintf(f, "    lw t1, 4(sp)\n"); // t1 = s[t-1]

                // Chuyển địa chỉ logic sang địa chỉ byte 
                fprintf(f, "    slli t1, t1, 2\n"); // t1 = s[t-1] * 4
                fprintf(f, "    sub t1, s0, t1\n"); // t1 = s0 - s[t-1] * 4

                //Ghi giá trị vào biến 
                fprintf(f, "    sw t0, 0(t1)\n"); // s[s[t-1]] = s[t]

                // Giải phóng bộ nhớ tạm trên stack
                fprintf(f, "    addi sp, sp, 8\n"); // t := t - 2
                break;
          

            //OPCODE so sánh
            case OP_GT: // Greater than: t := t - 1; if s[t] > s[t+1] then s[t] := 1 else s[t] := 0
                fprintf(f, "    lw t0, 4(sp)\n"); // Đọc toán hạng trái
                fprintf(f, "    lw t1, 0(sp)\n"); // Đọc toán hạng phải
                fprintf(f, "    addi sp, sp, 4\n"); // t := t - 1 

                fprintf(f, "    bgt t0, t1, GT_TRUE_%d\n", i); // if s[t] > s[t+1] then goto GT_TRUE
                fprintf(f, "    li t0, 0\n"); // else s[t] := 0
                fprintf(f, "    j GT_END_%d\n", i);
                fprintf(f, "GT_TRUE_%d:\n", i);
                fprintf(f, "    li t0, 1\n"); // s[t] := 1
                fprintf(f, "GT_END_%d:\n", i);
                fprintf(f, "    sw t0, 0(sp)\n"); // lưu kết quả 
                break;
            
            case OP_LT: // Less than: t := t - 1; if s[t] < s[t+1] then s[t] := 1 else s[t] := 0
                fprintf(f, "    lw t0, 4(sp)\n"); // Đọc toán hạng trái
                fprintf(f, "    lw t1, 0(sp)\n"); // Đọc toán hạng phải
                fprintf(f, "    addi sp, sp, 4\n"); // t := t - 1 

                fprintf(f, "    blt t0, t1, LT_TRUE_%d\n", i); // if s[t] < s[t+1] then goto LT_TRUE
                fprintf(f, "    li t0, 0\n"); // else s[t] := 0
                fprintf(f, "    j LT_END_%d\n", i);
                fprintf(f, "LT_TRUE_%d:\n", i);
                fprintf(f, "    li t0, 1\n"); // s[t] := 1
                fprintf(f, "LT_END_%d:\n", i);
                fprintf(f, "    sw t0, 0(sp)\n"); // lưu kết quả 
                break;

            case OP_LE: // Less or Equal: t := t - 1; if s[t] <= s[t+1] then s[t] := 1 else s[t] := 0
                fprintf(f, "    lw t0, 4(sp)\n"); // Đọc toán hạng trái
                fprintf(f, "    lw t1, 0(sp)\n"); // Đọc toán hạng phải
                fprintf(f, "    addi sp, sp, 4\n"); // t := t - 1 

                fprintf(f, "    ble t0, t1, LE_TRUE_%d\n", i); // if s[t] <= s[t+1] then goto LE_TRUE
                fprintf(f, "    li t0, 0\n"); // else s[t] := 0
                fprintf(f, "    j LE_END_%d\n", i);
                fprintf(f, "LE_TRUE_%d:\n", i);
                fprintf(f, "    li t0, 1\n"); // s[t] := 1
                fprintf(f, "LE_END_%d:\n", i);
                fprintf(f, "    sw t0, 0(sp)\n"); // lưu kết quả 
                break;

            case OP_GE: // Greater or Equal: t := t - 1; if s[t] >= s[t+1] then s[t] := 1 else s[t] := 0
                fprintf(f, "    lw t0, 4(sp)\n"); // Đọc toán hạng trái
                fprintf(f, "    lw t1, 0(sp)\n"); // Đọc toán hạng phải
                fprintf(f, "    addi sp, sp, 4\n"); // t := t - 1 

                fprintf(f, "    bge t0, t1, GE_TRUE_%d\n", i); // if s[t] >= s[t+1] then goto GE_TRUE
                fprintf(f, "    li t0, 0\n"); // else s[t] := 0
                fprintf(f, "    j GE_END_%d\n", i);
                fprintf(f, "GE_TRUE_%d:\n", i);
                fprintf(f, "    li t0, 1\n"); // s[t] := 1
                fprintf(f, "GE_END_%d:\n", i);
                fprintf(f, "    sw t0, 0(sp)\n"); // lưu kết quả 
                break;

            case OP_EQ: // Equal: t := t - 1; if s[t] == s[t+1] then s[t] := 1 else s[t] := 0
                fprintf(f, "    lw t0, 4(sp)\n"); // Đọc toán hạng trái
                fprintf(f, "    lw t1, 0(sp)\n"); // Đọc toán hạng phải
                fprintf(f, "    addi sp, sp, 4\n"); // t := t - 1 

                fprintf(f, "    beq t0, t1, EQ_TRUE_%d\n", i); // if s[t] == s[t+1] then goto EQ_TRUE
                fprintf(f, "    li t0, 0\n"); // else s[t] := 0
                fprintf(f, "    j EQ_END_%d\n", i);
                fprintf(f, "EQ_TRUE_%d:\n", i);
                fprintf(f, "    li t0, 1\n"); // s[t] := 1
                fprintf(f, "EQ_END_%d:\n", i);
                fprintf(f, "    sw t0, 0(sp)\n"); // lưu kết quả 
                break;

            case OP_NE: // Not Equal: t := t - 1; if s[t] != s[t+1] then s[t] := 1 else s[t] := 0
                fprintf(f, "    lw t0, 4(sp)\n"); // Đọc toán hạng trái
                fprintf(f, "    lw t1, 0(sp)\n"); // Đọc toán hạng phải
                fprintf(f, "    addi sp, sp, 4\n"); // t := t - 1 

                fprintf(f, "    bne t0, t1, NE_TRUE_%d\n", i); // if s[t] != s[t+1] then goto NE_TRUE
                fprintf(f, "    li t0, 0\n"); // else s[t] := 0
                fprintf(f, "    j NE_END_%d\n", i);
                fprintf(f, "NE_TRUE_%d:\n", i);
                fprintf(f, "    li t0, 1\n"); // s[t] := 1
                fprintf(f, "NE_END_%d:\n", i);
                fprintf(f, "    sw t0, 0(sp)\n"); // lưu kết quả 
                break;
            
            //OPCODE nhảy có điều kiện
            case OP_FJ: // Jump if False: t := t - 1; if s[t] == 0 then goto q
                fprintf(f, "    lw t0, 0(sp)\n"); // Đọc giá trị từ đỉnh stack
                fprintf(f, "    addi sp, sp, 4\n"); // t := t - 1
                fprintf(f, "    beq t0, zero, L%d\n", inst->q); // if s[t] == 0 then goto q
                break;  

            //OPCODE gọi hàm và thủ tục

              //case OP_CALL:

              //stack[t+2] = b; // Lưu Dynamic Link (Base cũ) vào stack[t+2]
              //stack[t+3] = pc; // Lưu địa chỉ của Instruction tiếp theo vào stack[t+3]
              //stack[t+4] = base(code[pc].p); // Lưu Static Link vào stack[t+4]

              //b = t + 1; // Cập nhật Base hiện tại (b) thành t + 1, vì frame mới sẽ bắt đầu từ vị trí t + 1

              //pc = code[pc].q - 1; // Cập nhật Program Counter (pc) để nhảy đến địa chỉ của hàm hoặc thủ tục được gọi. Trừ 1 vì sau khi kết thúc vòng lặp, pc sẽ được tăng lên 1, do đó cần trừ đi 1 để đảm bảo pc trỏ đến đúng địa chỉ của hàm hoặc thủ tục.

              //break;
            
            
            case OP_CALL: // Call: call p, q

                // 1. Tính Static Link: t0 = base(p)
                emitRiscVBase(f, inst->p);

                // 2. Lưu Dynamic Link: 
                fprintf(f, "    sw s1, -8(sp)\n"); //stack[t+2] = b

                // 3. Lưu địa chỉ của Instruction tiếp theo (Return Address)
                fprintf(f, "    la t1, L%d\n", i + 1); 
                fprintf(f, "    sw t1, -12(sp)\n"); // stack[t+3] = pc

                // 4. Lưu Static Link
                fprintf(f, "    sw t0, -16(sp)\n");

                // 5. Tính Base mới: b = t + 1
                fprintf(f, "    sub t2, s0, sp\n"); //t2= s0 - sp = số byte đã sử dụng trên stack
                fprintf(f, "    addi t2, t2, 4\n"); // Cộng thêm 4 byte cho ô Return Address
                fprintf(f, "    srli t2, t2, 2\n"); // Chuyển số byte sang số WORD

                // Cập nhật Base hiện tại
                fprintf(f, "    mv s1, t2\n"); //s1 = b = t + 1

                // 6. Nhảy đến hàm hoặc thủ tục
                fprintf(f, "    j L%d\n", inst->q);

                break;

            case OP_EP: // Exit Procedure: Quay lại chương trình gọi

                // 1. Tính địa chỉ byte bắt đầu frame
                fprintf(f, "    slli t0, s1, 2\n"); // Chuyển chỉ số WORD sang địa chỉ byte
                fprintf(f, "    sub t0, s0, t0\n"); // T0 = s0 - (s1 * 4) = địa chỉ byte bắt đầu frame

                // 2. Lấy Return Address
                fprintf(f, "    lw t1, -8(t0)\n"); //stack[t+3] = pc

                // 3. Khôi phục Base cũ từ Dynamic Link
                fprintf(f, "    lw s1, -4(t0)\n"); //stack[t+2] = b

                // 4. Thu hồi toàn bộ frame của thủ tục
                fprintf(f, "    addi sp, t0, 4\n"); // Giải phóng bộ nhớ tạm trên stack, cộng thêm 4 byte cho ô Return Address

                // 5. Quay lại chương trình gọi
                fprintf(f, "    jalr zero, 0(t1)\n"); //jalr: jump and link register, zero: không lưu địa chỉ quay lại, 0(t1): nhảy đến địa chỉ trong t1

                break;
            
            case OP_EF: // Exit Function: Quay lại chương trình gọi
                 
                // 1. Tính địa chỉ byte bắt đầu frame
                fprintf(f, "    slli t0, s1, 2\n"); 
                fprintf(f, "    sub t0, s0, t0\n"); // T0 = s0 - (s1 * 4) = địa chỉ byte bắt đầu frame

                // 2. Lấy Return Address
                fprintf(f, "    lw t1, -8(t0)\n"); //stack[t+3] = pc

                // 3. Khôi phục Base cũ
                fprintf(f, "    lw s1, -4(t0)\n"); //stack[t+2] = b

                // 4. Giữ lại ô Return Value trên đỉnh stack do hàm có giá trị trả về
                fprintf(f, "    mv sp, t0\n");

                // 5. Quay lại chương trình gọi
                fprintf(f, "    jalr zero, 0(t1)\n");

                break;



            
            default:
                fprintf(stderr,
                        "Unsupported opcode: %d\n",
                        inst->op);
                return 0;
        }
    }
      // Đoạn xử lý lỗi chia cho 0
    fprintf(f, "\nkpl_div_zero:\n"); 
    fprintf(f, "    la a0, msg_div_zero\n"); //la: load address
    fprintf(f, "    li a7, 4\n"); //a7 = 4 là syscall write string
    fprintf(f, "    ecall\n");
    fprintf(f, "    li a7, 10\n"); // exit
    fprintf(f, "    ecall\n");

    return 1;
}


int serialize(char* fileName) { 

    FILE* f;
    int ok = 1;

    // Tìm phần mở rộng của tên file
    const char* ext = strrchr(fileName, '.');

    // Kiểm tra có phải file .s hay không
    int isRiscV = (ext != NULL &&
                   strcmp(ext, ".s") == 0);

    // .s là file văn bản
    // Các định dạng cũ là file nhị phân
    f = fopen(fileName, isRiscV ? "w" : "wb"); // Mở file để ghi, nếu là .s thì mở ở chế độ văn bản, còn lại mở ở chế độ nhị phân

    if (f == NULL)
        return IO_ERROR;

    if (isRiscV) {
        // Xuất hợp ngữ RISC-V
        ok = saveRiscVCode(codeBlock, f); 
    } else {
        // Giữ nguyên cách xuất mã KPL cũ
        saveCode(codeBlock, f);
    }

    if (ferror(f))
        ok = 0;

    if (fclose(f) != 0)
        ok = 0;

    return ok ? IO_SUCCESS : IO_ERROR;
}
