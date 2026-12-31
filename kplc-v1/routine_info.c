#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "routine_info.h"

RoutineInfo *v1Routines;
int v1RoutineCount;
static int entryOf(const Object *o) {
    if (o->kind == OBJ_PROGRAM) return o->progAttrs->codeAddress;
    if (o->kind == OBJ_FUNCTION) return o->funcAttrs->codeAddress;
    return o->procAttrs->codeAddress;
}
/* Lưu metadata của main/hàm/thủ tục: tên, vị trí bắt đầu trong CodeBlock,
 * số ô frame, số tham số, có phải hàm hay không, vị trí routine cha
 * và các ô tham số VAR chứa địa chỉ. Đệ quy lưu cả routine khai báo bên trong.
 * Sao chép dữ liệu để backend vẫn dùng được sau khi Symbol Table bị xóa. */
static void capture(const Object *o) {
    Scope *scope;
    int params = 0;
    /* Lấy phạm vi chứa biến và số tham số của routine. */
    if (o->kind == OBJ_PROGRAM) scope = o->progAttrs->scope;
    else if (o->kind == OBJ_FUNCTION) {
        scope = o->funcAttrs->scope; params = o->funcAttrs->paramCount;
    } else { scope = o->procAttrs->scope; params = o->procAttrs->paramCount; }
    /* Mở rộng bảng metadata thêm một phần tử rồi khởi tạo phần tử mới. */
    RoutineInfo *next = realloc(v1Routines, (v1RoutineCount + 1) * sizeof(*next));
    if (!next) { fprintf(stderr, "V1: không đủ bộ nhớ metadata\n"); exit(EXIT_FAILURE); }
    v1Routines = next;
    RoutineInfo *r = &v1Routines[v1RoutineCount++];
    memset(r, 0, sizeof(*r));
    /* Sao chép tên, vị trí trong CodeBlock, số ô frame và phạm vi cha. */
    memcpy(r->name, o->name, MAX_IDENT_LEN);
    r->entry = entryOf(o); r->frameWords = scope->frameSize;
    r->paramCount = params; r->isFunction = o->kind == OBJ_FUNCTION;
    r->parentEntry = scope->outer ? entryOf(scope->outer->owner) : -1;
    /* Đánh dấu ô tham số VAR: ô này chứa địa chỉ, không phải giá trị biến. */
    r->referenceSlots = calloc((size_t)r->frameWords, 1);
    if (!r->referenceSlots) { fprintf(stderr, "V1: không đủ bộ nhớ frame\n"); exit(EXIT_FAILURE); }
    for (ObjectNode *n = scope->objList; n; n = n->next) {
        Object *obj = n->object;
        if (obj->kind == OBJ_PARAMETER && obj->paramAttrs->kind == PARAM_REFERENCE)
            r->referenceSlots[obj->paramAttrs->localOffset] = 1;
    }
    /* Không giữ con trỏ Scope/Object vì frontend sẽ giải phóng chúng. */
    /* Tiếp tục giữ metadata của các hàm/thủ tục được khai báo bên trong. */
    for (ObjectNode *n = scope->objList; n; n = n->next)
        if (n->object->kind == OBJ_FUNCTION || n->object->kind == OBJ_PROCEDURE)
            capture(n->object);
}
void routinesFree(void) {
    for (int i = 0; i < v1RoutineCount; ++i) free(v1Routines[i].referenceSlots);
    free(v1Routines); v1Routines = NULL; v1RoutineCount = 0;
}
void routinesCapture(const SymTab *table) { routinesFree(); capture(table->program); }
int routineFind(int entry) {
    for (int i = 0; i < v1RoutineCount; ++i) if (v1Routines[i].entry == entry) return i;
    return -1;
}
