// Lean compiler output
// Module: F2AuditMain
// Imports: public import Init public meta import Init public import F2Upper
#include <lean/lean.h>
#if defined(__clang__)
#pragma clang diagnostic ignored "-Wunused-parameter"
#pragma clang diagnostic ignored "-Wunused-label"
#elif defined(__GNUC__) && !defined(__CLANG__)
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wunused-label"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#endif
#ifdef __cplusplus
extern "C" {
#endif
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
uint8_t l_Nat_testBit(lean_object*, lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_FullFrontier_f2Encode(lean_object*, lean_object*, lean_object*);
lean_object* l_List_finRange(lean_object*);
lean_object* lp_agiBlueprint_FullFrontier_f2Decode(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_FullFrontier_maskedSurvivors___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_FullFrontier_runRetry(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* l_Nat_reprFast(lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* l_IO_FS_Stream_putStrLn(lean_object*, lean_object*);
lean_object* l_Bool_toNat(uint8_t);
lean_object* lean_nat_mod(lean_object*, lean_object*);
lean_object* l_List_ofFn___redArg(lean_object*, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* l_List_reverse___redArg(lean_object*);
lean_object* l_List_lengthTR___redArg(lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* lean_nat_pow(lean_object*, lean_object*);
lean_object* l_List_range(lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
lean_object* l_String_splitOnAux(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_String_Slice_trimAscii(lean_object*);
lean_object* l_String_Slice_toString(lean_object*);
lean_object* l_String_Slice_toNat_x3f(lean_object*);
lean_object* lean_get_stdout();
uint8_t l_List_beq___at___00Lean_Syntax_instBEqPreresolved_beq_spec__0(lean_object*, lean_object*);
uint8_t l_List_isEmpty___redArg(lean_object*);
lean_object* lean_get_stdin();
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_tracePlan___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_tracePlan___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_tracePlan(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_tracePlan___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_ArchiveAudit_maskBits___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_maskBits___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_maskBits(lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_ArchiveAudit_costField___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "-1"};
static const lean_object* lp_agiBlueprint_ArchiveAudit_costField___closed__0 = (const lean_object*)&lp_agiBlueprint_ArchiveAudit_costField___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_costField(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00ArchiveAudit_grid_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00ArchiveAudit_grid_spec__2(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00ArchiveAudit_grid_spec__2___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___redArg___lam__0(uint8_t, lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = " -1 -1 "};
static const lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___redArg___closed__0 = (const lean_object*)&lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___redArg___closed__0_value;
static const lean_string_object lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = " "};
static const lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___redArg___closed__1 = (const lean_object*)&lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___redArg___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__4_spec__4___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__4_spec__4___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__4___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__4___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_grid_spec__5___redArg___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_grid_spec__5___redArg___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_grid_spec__5___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_grid_spec__5___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00ArchiveAudit_grid_spec__1(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_ArchiveAudit_grid___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 27, .m_capacity = 27, .m_length = 26, .m_data = "invalid archive audit grid"};
static const lean_object* lp_agiBlueprint_ArchiveAudit_grid___closed__0 = (const lean_object*)&lp_agiBlueprint_ArchiveAudit_grid___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_ArchiveAudit_grid___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 18}, .m_objs = {((lean_object*)&lp_agiBlueprint_ArchiveAudit_grid___closed__0_value)}};
static const lean_object* lp_agiBlueprint_ArchiveAudit_grid___closed__1 = (const lean_object*)&lp_agiBlueprint_ArchiveAudit_grid___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_grid(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_grid___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__4(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_grid_spec__5(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_grid_spec__5___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__4_spec__4(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__4_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_ArchiveAudit_chain___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*0 + 8, .m_other = 0, .m_tag = 0}, .m_objs = {LEAN_SCALAR_PTR_LITERAL(0, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_agiBlueprint_ArchiveAudit_chain___redArg___closed__0 = (const lean_object*)&lp_agiBlueprint_ArchiveAudit_chain___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_chain___redArg___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_chain___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_chain___redArg___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_chain___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_chain(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_chain___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___redArg___lam__0(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___redArg___lam__0___boxed(lean_object*);
static const lean_closure_object lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___redArg___lam__0___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___redArg___closed__0 = (const lean_object*)&lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___redArg___closed__0_value;
static lean_once_cell_t lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___redArg___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___redArg___closed__1;
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__1___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__1___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_controls_spec__2___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_controls_spec__2___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__3___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(2) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__3___redArg___closed__0 = (const lean_object*)&lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__3___redArg___closed__0_value;
static const lean_ctor_object lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__3___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__3___redArg___closed__0_value)}};
static const lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__3___redArg___closed__1 = (const lean_object*)&lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__3___redArg___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__3___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__3___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_ArchiveAudit_controls___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*3 + 0, .m_other = 3, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(4) << 1) | 1)),((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_ArchiveAudit_controls___closed__0 = (const lean_object*)&lp_agiBlueprint_ArchiveAudit_controls___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_controls(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_controls___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_controls_spec__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_controls_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg___lam__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 37, .m_capacity = 37, .m_length = 36, .m_data = "expected n B Q E price penalty stale"};
static const lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg___lam__0___closed__0 = (const lean_object*)&lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg___lam__0___closed__0_value;
static const lean_ctor_object lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg___lam__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 18}, .m_objs = {((lean_object*)&lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg___lam__0___closed__0_value)}};
static const lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg___lam__0___closed__1 = (const lean_object*)&lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg___lam__0___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg___lam__0(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapM_loop___at___00main_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_main___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 18, .m_capacity = 18, .m_length = 17, .m_data = "unknown arguments"};
static const lean_object* lp_agiBlueprint_main___closed__0 = (const lean_object*)&lp_agiBlueprint_main___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_main___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 18}, .m_objs = {((lean_object*)&lp_agiBlueprint_main___closed__0_value)}};
static const lean_object* lp_agiBlueprint_main___closed__1 = (const lean_object*)&lp_agiBlueprint_main___closed__1_value;
static const lean_string_object lp_agiBlueprint_main___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "--controls"};
static const lean_object* lp_agiBlueprint_main___closed__2 = (const lean_object*)&lp_agiBlueprint_main___closed__2_value;
static const lean_ctor_object lp_agiBlueprint_main___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_main___closed__2_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_main___closed__3 = (const lean_object*)&lp_agiBlueprint_main___closed__3_value;
LEAN_EXPORT lean_object* _lean_main(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_main___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_tracePlan___redArg(lean_object* v_reply_1_, lean_object* v_x_2_, lean_object* v_x_3_){
_start:
{
if (lean_obj_tag(v_x_3_) == 0)
{
uint8_t v_a_4_; lean_object* v___x_5_; lean_object* v___x_6_; lean_object* v___x_7_; lean_object* v___x_8_; 
lean_dec_ref(v_reply_1_);
v_a_4_ = lean_ctor_get_uint8(v_x_3_, 0);
lean_dec_ref_known(v_x_3_, 0);
v___x_5_ = lean_unsigned_to_nat(0u);
v___x_6_ = lean_box(v_a_4_);
v___x_7_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_7_, 0, v___x_6_);
lean_ctor_set(v___x_7_, 1, v___x_5_);
v___x_8_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_8_, 0, v___x_7_);
return v___x_8_;
}
else
{
if (lean_obj_tag(v_x_2_) == 0)
{
lean_object* v___x_9_; 
lean_dec_ref_known(v_x_3_, 1);
lean_dec_ref(v_reply_1_);
v___x_9_ = lean_box(0);
return v___x_9_;
}
else
{
lean_object* v_a_10_; lean_object* v___x_12_; uint8_t v_isShared_13_; uint8_t v_isSharedCheck_44_; 
v_a_10_ = lean_ctor_get(v_x_3_, 0);
v_isSharedCheck_44_ = !lean_is_exclusive(v_x_3_);
if (v_isSharedCheck_44_ == 0)
{
v___x_12_ = v_x_3_;
v_isShared_13_ = v_isSharedCheck_44_;
goto v_resetjp_11_;
}
else
{
lean_inc(v_a_10_);
lean_dec(v_x_3_);
v___x_12_ = lean_box(0);
v_isShared_13_ = v_isSharedCheck_44_;
goto v_resetjp_11_;
}
v_resetjp_11_:
{
lean_object* v_head_14_; lean_object* v_tail_15_; lean_object* v___y_17_; uint8_t v___x_39_; 
v_head_14_ = lean_ctor_get(v_x_2_, 0);
v_tail_15_ = lean_ctor_get(v_x_2_, 1);
v___x_39_ = lean_unbox(v_head_14_);
if (v___x_39_ == 0)
{
lean_object* v___x_41_; 
lean_inc_ref(v_reply_1_);
if (v_isShared_13_ == 0)
{
lean_ctor_set(v___x_12_, 0, v_reply_1_);
v___x_41_ = v___x_12_;
goto v_reusejp_40_;
}
else
{
lean_object* v_reuseFailAlloc_42_; 
v_reuseFailAlloc_42_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_42_, 0, v_reply_1_);
v___x_41_ = v_reuseFailAlloc_42_;
goto v_reusejp_40_;
}
v_reusejp_40_:
{
v___y_17_ = v___x_41_;
goto v___jp_16_;
}
}
else
{
lean_object* v___x_43_; 
lean_del_object(v___x_12_);
v___x_43_ = lean_box(0);
v___y_17_ = v___x_43_;
goto v___jp_16_;
}
v___jp_16_:
{
lean_object* v___x_18_; lean_object* v___x_19_; 
v___x_18_ = lean_apply_1(v_a_10_, v___y_17_);
v___x_19_ = lp_agiBlueprint_ArchiveAudit_tracePlan___redArg(v_reply_1_, v_tail_15_, v___x_18_);
if (lean_obj_tag(v___x_19_) == 0)
{
return v___x_19_;
}
else
{
lean_object* v_val_20_; lean_object* v___x_22_; uint8_t v_isShared_23_; uint8_t v_isSharedCheck_38_; 
v_val_20_ = lean_ctor_get(v___x_19_, 0);
v_isSharedCheck_38_ = !lean_is_exclusive(v___x_19_);
if (v_isSharedCheck_38_ == 0)
{
v___x_22_ = v___x_19_;
v_isShared_23_ = v_isSharedCheck_38_;
goto v_resetjp_21_;
}
else
{
lean_inc(v_val_20_);
lean_dec(v___x_19_);
v___x_22_ = lean_box(0);
v_isShared_23_ = v_isSharedCheck_38_;
goto v_resetjp_21_;
}
v_resetjp_21_:
{
lean_object* v_fst_24_; lean_object* v_snd_25_; lean_object* v___x_27_; uint8_t v_isShared_28_; uint8_t v_isSharedCheck_37_; 
v_fst_24_ = lean_ctor_get(v_val_20_, 0);
v_snd_25_ = lean_ctor_get(v_val_20_, 1);
v_isSharedCheck_37_ = !lean_is_exclusive(v_val_20_);
if (v_isSharedCheck_37_ == 0)
{
v___x_27_ = v_val_20_;
v_isShared_28_ = v_isSharedCheck_37_;
goto v_resetjp_26_;
}
else
{
lean_inc(v_snd_25_);
lean_inc(v_fst_24_);
lean_dec(v_val_20_);
v___x_27_ = lean_box(0);
v_isShared_28_ = v_isSharedCheck_37_;
goto v_resetjp_26_;
}
v_resetjp_26_:
{
lean_object* v___x_29_; lean_object* v___x_30_; lean_object* v___x_32_; 
v___x_29_ = lean_unsigned_to_nat(1u);
v___x_30_ = lean_nat_add(v_snd_25_, v___x_29_);
lean_dec(v_snd_25_);
if (v_isShared_28_ == 0)
{
lean_ctor_set(v___x_27_, 1, v___x_30_);
v___x_32_ = v___x_27_;
goto v_reusejp_31_;
}
else
{
lean_object* v_reuseFailAlloc_36_; 
v_reuseFailAlloc_36_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_36_, 0, v_fst_24_);
lean_ctor_set(v_reuseFailAlloc_36_, 1, v___x_30_);
v___x_32_ = v_reuseFailAlloc_36_;
goto v_reusejp_31_;
}
v_reusejp_31_:
{
lean_object* v___x_34_; 
if (v_isShared_23_ == 0)
{
lean_ctor_set(v___x_22_, 0, v___x_32_);
v___x_34_ = v___x_22_;
goto v_reusejp_33_;
}
else
{
lean_object* v_reuseFailAlloc_35_; 
v_reuseFailAlloc_35_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_35_, 0, v___x_32_);
v___x_34_ = v_reuseFailAlloc_35_;
goto v_reusejp_33_;
}
v_reusejp_33_:
{
return v___x_34_;
}
}
}
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_tracePlan___redArg___boxed(lean_object* v_reply_45_, lean_object* v_x_46_, lean_object* v_x_47_){
_start:
{
lean_object* v_res_48_; 
v_res_48_ = lp_agiBlueprint_ArchiveAudit_tracePlan___redArg(v_reply_45_, v_x_46_, v_x_47_);
lean_dec(v_x_46_);
return v_res_48_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_tracePlan(lean_object* v_n_49_, lean_object* v_reply_50_, lean_object* v_x_51_, lean_object* v_x_52_){
_start:
{
lean_object* v___x_53_; 
v___x_53_ = lp_agiBlueprint_ArchiveAudit_tracePlan___redArg(v_reply_50_, v_x_51_, v_x_52_);
return v___x_53_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_tracePlan___boxed(lean_object* v_n_54_, lean_object* v_reply_55_, lean_object* v_x_56_, lean_object* v_x_57_){
_start:
{
lean_object* v_res_58_; 
v_res_58_ = lp_agiBlueprint_ArchiveAudit_tracePlan(v_n_54_, v_reply_55_, v_x_56_, v_x_57_);
lean_dec(v_x_56_);
lean_dec(v_n_54_);
return v_res_58_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_ArchiveAudit_maskBits___lam__0(lean_object* v_bits_59_, lean_object* v_i_60_){
_start:
{
uint8_t v___x_61_; 
v___x_61_ = l_Nat_testBit(v_bits_59_, v_i_60_);
return v___x_61_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_maskBits___lam__0___boxed(lean_object* v_bits_62_, lean_object* v_i_63_){
_start:
{
uint8_t v_res_64_; lean_object* v_r_65_; 
v_res_64_ = lp_agiBlueprint_ArchiveAudit_maskBits___lam__0(v_bits_62_, v_i_63_);
lean_dec(v_i_63_);
lean_dec(v_bits_62_);
v_r_65_ = lean_box(v_res_64_);
return v_r_65_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_maskBits(lean_object* v_q_66_, lean_object* v_bits_67_){
_start:
{
lean_object* v___f_68_; lean_object* v___x_69_; 
v___f_68_ = lean_alloc_closure((void*)(lp_agiBlueprint_ArchiveAudit_maskBits___lam__0___boxed), 2, 1);
lean_closure_set(v___f_68_, 0, v_bits_67_);
v___x_69_ = l_List_ofFn___redArg(v_q_66_, v___f_68_);
return v___x_69_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_costField(lean_object* v_x_71_){
_start:
{
if (lean_obj_tag(v_x_71_) == 0)
{
lean_object* v___x_72_; 
v___x_72_ = ((lean_object*)(lp_agiBlueprint_ArchiveAudit_costField___closed__0));
return v___x_72_;
}
else
{
lean_object* v_val_73_; lean_object* v___x_74_; 
v_val_73_ = lean_ctor_get(v_x_71_, 0);
lean_inc(v_val_73_);
lean_dec_ref_known(v_x_71_, 1);
v___x_74_ = l_Nat_reprFast(v_val_73_);
return v___x_74_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00ArchiveAudit_grid_spec__0(lean_object* v_a_75_, lean_object* v_a_76_){
_start:
{
if (lean_obj_tag(v_a_75_) == 0)
{
lean_object* v___x_77_; 
v___x_77_ = l_List_reverse___redArg(v_a_76_);
return v___x_77_;
}
else
{
lean_object* v_head_78_; uint8_t v___x_79_; 
v_head_78_ = lean_ctor_get(v_a_75_, 0);
v___x_79_ = lean_unbox(v_head_78_);
if (v___x_79_ == 0)
{
lean_object* v_tail_80_; 
v_tail_80_ = lean_ctor_get(v_a_75_, 1);
lean_inc(v_tail_80_);
lean_dec_ref_known(v_a_75_, 2);
v_a_75_ = v_tail_80_;
goto _start;
}
else
{
lean_object* v_tail_82_; lean_object* v___x_84_; uint8_t v_isShared_85_; uint8_t v_isSharedCheck_90_; 
lean_inc(v_head_78_);
v_tail_82_ = lean_ctor_get(v_a_75_, 1);
v_isSharedCheck_90_ = !lean_is_exclusive(v_a_75_);
if (v_isSharedCheck_90_ == 0)
{
lean_object* v_unused_91_; 
v_unused_91_ = lean_ctor_get(v_a_75_, 0);
lean_dec(v_unused_91_);
v___x_84_ = v_a_75_;
v_isShared_85_ = v_isSharedCheck_90_;
goto v_resetjp_83_;
}
else
{
lean_inc(v_tail_82_);
lean_dec(v_a_75_);
v___x_84_ = lean_box(0);
v_isShared_85_ = v_isSharedCheck_90_;
goto v_resetjp_83_;
}
v_resetjp_83_:
{
lean_object* v___x_87_; 
if (v_isShared_85_ == 0)
{
lean_ctor_set(v___x_84_, 1, v_a_76_);
v___x_87_ = v___x_84_;
goto v_reusejp_86_;
}
else
{
lean_object* v_reuseFailAlloc_89_; 
v_reuseFailAlloc_89_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_89_, 0, v_head_78_);
lean_ctor_set(v_reuseFailAlloc_89_, 1, v_a_76_);
v___x_87_ = v_reuseFailAlloc_89_;
goto v_reusejp_86_;
}
v_reusejp_86_:
{
v_a_75_ = v_tail_82_;
v_a_76_ = v___x_87_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00ArchiveAudit_grid_spec__2(lean_object* v_e_92_, lean_object* v_a_93_, lean_object* v_a_94_){
_start:
{
if (lean_obj_tag(v_a_93_) == 0)
{
lean_object* v___x_95_; 
v___x_95_ = l_List_reverse___redArg(v_a_94_);
return v___x_95_;
}
else
{
lean_object* v_head_96_; lean_object* v_tail_97_; lean_object* v___x_99_; uint8_t v_isShared_100_; uint8_t v_isSharedCheck_110_; 
v_head_96_ = lean_ctor_get(v_a_93_, 0);
v_tail_97_ = lean_ctor_get(v_a_93_, 1);
v_isSharedCheck_110_ = !lean_is_exclusive(v_a_93_);
if (v_isSharedCheck_110_ == 0)
{
v___x_99_ = v_a_93_;
v_isShared_100_ = v_isSharedCheck_110_;
goto v_resetjp_98_;
}
else
{
lean_inc(v_tail_97_);
lean_inc(v_head_96_);
lean_dec(v_a_93_);
v___x_99_ = lean_box(0);
v_isShared_100_ = v_isSharedCheck_110_;
goto v_resetjp_98_;
}
v_resetjp_98_:
{
lean_object* v___x_101_; lean_object* v___x_102_; lean_object* v___x_103_; uint8_t v___x_104_; 
v___x_101_ = lean_box(0);
lean_inc(v_head_96_);
v___x_102_ = lp_agiBlueprint_List_filterTR_loop___at___00ArchiveAudit_grid_spec__0(v_head_96_, v___x_101_);
v___x_103_ = l_List_lengthTR___redArg(v___x_102_);
lean_dec(v___x_102_);
v___x_104_ = lean_nat_dec_le(v___x_103_, v_e_92_);
lean_dec(v___x_103_);
if (v___x_104_ == 0)
{
lean_del_object(v___x_99_);
lean_dec(v_head_96_);
v_a_93_ = v_tail_97_;
goto _start;
}
else
{
lean_object* v___x_107_; 
if (v_isShared_100_ == 0)
{
lean_ctor_set(v___x_99_, 1, v_a_94_);
v___x_107_ = v___x_99_;
goto v_reusejp_106_;
}
else
{
lean_object* v_reuseFailAlloc_109_; 
v_reuseFailAlloc_109_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_109_, 0, v_head_96_);
lean_ctor_set(v_reuseFailAlloc_109_, 1, v_a_94_);
v___x_107_ = v_reuseFailAlloc_109_;
goto v_reusejp_106_;
}
v_reusejp_106_:
{
v_a_93_ = v_tail_97_;
v_a_94_ = v___x_107_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00ArchiveAudit_grid_spec__2___boxed(lean_object* v_e_111_, lean_object* v_a_112_, lean_object* v_a_113_){
_start:
{
lean_object* v_res_114_; 
v_res_114_ = lp_agiBlueprint_List_filterTR_loop___at___00ArchiveAudit_grid_spec__2(v_e_111_, v_a_112_, v_a_113_);
lean_dec(v_e_111_);
return v_res_114_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___redArg___lam__0(uint8_t v___x_115_, lean_object* v_a_116_, lean_object* v_a_117_, uint8_t v___x_118_, lean_object* v___x_119_, lean_object* v___x_120_, lean_object* v_i_121_){
_start:
{
lean_object* v___y_123_; 
if (v___x_115_ == 0)
{
uint8_t v___x_127_; 
v___x_127_ = l_Nat_testBit(v_a_116_, v_i_121_);
return v___x_127_;
}
else
{
uint8_t v___x_128_; 
v___x_128_ = lean_nat_dec_eq(v_i_121_, v_a_117_);
if (v___x_128_ == 0)
{
uint8_t v___x_129_; 
v___x_129_ = lean_nat_dec_eq(v_a_117_, v___x_119_);
if (v___x_129_ == 0)
{
v___y_123_ = v___x_119_;
goto v___jp_122_;
}
else
{
v___y_123_ = v___x_120_;
goto v___jp_122_;
}
}
else
{
uint8_t v___x_130_; 
v___x_130_ = l_Nat_testBit(v_a_116_, v_i_121_);
return v___x_130_;
}
}
v___jp_122_:
{
uint8_t v___x_124_; 
v___x_124_ = lean_nat_dec_eq(v_i_121_, v___y_123_);
if (v___x_124_ == 0)
{
uint8_t v___x_125_; 
v___x_125_ = l_Nat_testBit(v_a_116_, v_i_121_);
return v___x_125_;
}
else
{
uint8_t v___x_126_; 
v___x_126_ = l_Nat_testBit(v_a_116_, v_i_121_);
if (v___x_126_ == 0)
{
return v___x_124_;
}
else
{
return v___x_118_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___redArg___lam__0___boxed(lean_object* v___x_131_, lean_object* v_a_132_, lean_object* v_a_133_, lean_object* v___x_134_, lean_object* v___x_135_, lean_object* v___x_136_, lean_object* v_i_137_){
_start:
{
uint8_t v___x_3010__boxed_138_; uint8_t v___x_3011__boxed_139_; uint8_t v_res_140_; lean_object* v_r_141_; 
v___x_3010__boxed_138_ = lean_unbox(v___x_131_);
v___x_3011__boxed_139_ = lean_unbox(v___x_134_);
v_res_140_ = lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___redArg___lam__0(v___x_3010__boxed_138_, v_a_132_, v_a_133_, v___x_3011__boxed_139_, v___x_135_, v___x_136_, v_i_137_);
lean_dec(v_i_137_);
lean_dec(v___x_136_);
lean_dec(v___x_135_);
lean_dec(v_a_133_);
lean_dec(v_a_132_);
v_r_141_ = lean_box(v_res_140_);
return v_r_141_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___redArg(lean_object* v_n_144_, lean_object* v_a_145_, lean_object* v_stale_146_, lean_object* v_a_147_, lean_object* v_price_148_, lean_object* v_penalty_149_, lean_object* v___x_150_, lean_object* v___x_151_, lean_object* v_out_152_, lean_object* v_as_x27_153_, lean_object* v_b_154_){
_start:
{
if (lean_obj_tag(v_as_x27_153_) == 0)
{
lean_object* v___x_156_; 
lean_dec_ref(v_out_152_);
lean_dec(v___x_151_);
lean_dec_ref(v___x_150_);
lean_dec(v_penalty_149_);
lean_dec(v_a_147_);
lean_dec(v_a_145_);
lean_dec(v_n_144_);
v___x_156_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_156_, 0, v_b_154_);
return v___x_156_;
}
else
{
lean_object* v_head_157_; lean_object* v_tail_158_; lean_object* v___x_159_; uint8_t v___x_160_; uint8_t v___x_161_; lean_object* v___x_162_; lean_object* v___x_163_; lean_object* v___x_164_; lean_object* v___f_165_; lean_object* v___x_166_; lean_object* v___x_167_; lean_object* v___x_168_; lean_object* v___x_169_; 
v_head_157_ = lean_ctor_get(v_as_x27_153_, 0);
v_tail_158_ = lean_ctor_get(v_as_x27_153_, 1);
v___x_159_ = lean_unsigned_to_nat(1u);
v___x_160_ = lean_nat_dec_eq(v_stale_146_, v___x_159_);
v___x_161_ = lean_nat_dec_lt(v___x_159_, v_stale_146_);
v___x_162_ = lean_unsigned_to_nat(0u);
v___x_163_ = lean_box(v___x_160_);
v___x_164_ = lean_box(v___x_161_);
lean_inc_n(v_a_145_, 3);
lean_inc(v_a_147_);
v___f_165_ = lean_alloc_closure((void*)(lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___redArg___lam__0___boxed), 7, 6);
lean_closure_set(v___f_165_, 0, v___x_163_);
lean_closure_set(v___f_165_, 1, v_a_147_);
lean_closure_set(v___f_165_, 2, v_a_145_);
lean_closure_set(v___f_165_, 3, v___x_164_);
lean_closure_set(v___f_165_, 4, v___x_162_);
lean_closure_set(v___f_165_, 5, v___x_159_);
lean_inc_ref(v___f_165_);
lean_inc_n(v_n_144_, 2);
v___x_166_ = lean_alloc_closure((void*)(lp_agiBlueprint_FullFrontier_maskedSurvivors___boxed), 4, 3);
lean_closure_set(v___x_166_, 0, v_n_144_);
lean_closure_set(v___x_166_, 1, v___f_165_);
lean_closure_set(v___x_166_, 2, v_a_145_);
v___x_167_ = lean_box(0);
lean_inc_ref_n(v___x_150_, 2);
lean_inc(v_penalty_149_);
v___x_168_ = lp_agiBlueprint_FullFrontier_runRetry(v_n_144_, v___f_165_, v_a_145_, v_price_148_, v_penalty_149_, v_head_157_, v___x_150_);
v___x_169_ = lp_agiBlueprint_ArchiveAudit_tracePlan___redArg(v___x_166_, v_head_157_, v___x_150_);
if (lean_obj_tag(v___x_169_) == 0)
{
lean_object* v___x_170_; lean_object* v___x_171_; lean_object* v___x_172_; lean_object* v___x_173_; lean_object* v___x_174_; lean_object* v___x_175_; 
lean_inc(v___x_151_);
v___x_170_ = l_Nat_reprFast(v___x_151_);
v___x_171_ = ((lean_object*)(lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___redArg___closed__0));
v___x_172_ = lean_string_append(v___x_170_, v___x_171_);
v___x_173_ = lp_agiBlueprint_ArchiveAudit_costField(v___x_168_);
v___x_174_ = lean_string_append(v___x_172_, v___x_173_);
lean_dec_ref(v___x_173_);
lean_inc_ref(v_out_152_);
v___x_175_ = l_IO_FS_Stream_putStrLn(v_out_152_, v___x_174_);
if (lean_obj_tag(v___x_175_) == 0)
{
lean_dec_ref_known(v___x_175_, 1);
v_as_x27_153_ = v_tail_158_;
v_b_154_ = v___x_167_;
goto _start;
}
else
{
lean_dec_ref(v_out_152_);
lean_dec(v___x_151_);
lean_dec_ref(v___x_150_);
lean_dec(v_penalty_149_);
lean_dec(v_a_147_);
lean_dec(v_a_145_);
lean_dec(v_n_144_);
return v___x_175_;
}
}
else
{
lean_object* v_val_177_; lean_object* v_fst_178_; lean_object* v_snd_179_; lean_object* v___x_180_; lean_object* v___x_181_; lean_object* v___x_182_; uint8_t v___x_183_; lean_object* v___x_184_; lean_object* v___x_185_; lean_object* v___x_186_; lean_object* v___x_187_; lean_object* v___x_188_; lean_object* v___x_189_; lean_object* v___x_190_; lean_object* v___x_191_; lean_object* v___x_192_; lean_object* v___x_193_; 
v_val_177_ = lean_ctor_get(v___x_169_, 0);
lean_inc(v_val_177_);
lean_dec_ref_known(v___x_169_, 1);
v_fst_178_ = lean_ctor_get(v_val_177_, 0);
lean_inc(v_fst_178_);
v_snd_179_ = lean_ctor_get(v_val_177_, 1);
lean_inc(v_snd_179_);
lean_dec(v_val_177_);
lean_inc(v___x_151_);
v___x_180_ = l_Nat_reprFast(v___x_151_);
v___x_181_ = ((lean_object*)(lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___redArg___closed__1));
v___x_182_ = lean_string_append(v___x_180_, v___x_181_);
v___x_183_ = lean_unbox(v_fst_178_);
lean_dec(v_fst_178_);
v___x_184_ = l_Bool_toNat(v___x_183_);
v___x_185_ = l_Nat_reprFast(v___x_184_);
v___x_186_ = lean_string_append(v___x_182_, v___x_185_);
lean_dec_ref(v___x_185_);
v___x_187_ = lean_string_append(v___x_186_, v___x_181_);
v___x_188_ = l_Nat_reprFast(v_snd_179_);
v___x_189_ = lean_string_append(v___x_187_, v___x_188_);
lean_dec_ref(v___x_188_);
v___x_190_ = lean_string_append(v___x_189_, v___x_181_);
v___x_191_ = lp_agiBlueprint_ArchiveAudit_costField(v___x_168_);
v___x_192_ = lean_string_append(v___x_190_, v___x_191_);
lean_dec_ref(v___x_191_);
lean_inc_ref(v_out_152_);
v___x_193_ = l_IO_FS_Stream_putStrLn(v_out_152_, v___x_192_);
if (lean_obj_tag(v___x_193_) == 0)
{
lean_dec_ref_known(v___x_193_, 1);
v_as_x27_153_ = v_tail_158_;
v_b_154_ = v___x_167_;
goto _start;
}
else
{
lean_dec_ref(v_out_152_);
lean_dec(v___x_151_);
lean_dec_ref(v___x_150_);
lean_dec(v_penalty_149_);
lean_dec(v_a_147_);
lean_dec(v_a_145_);
lean_dec(v_n_144_);
return v___x_193_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___redArg___boxed(lean_object* v_n_195_, lean_object* v_a_196_, lean_object* v_stale_197_, lean_object* v_a_198_, lean_object* v_price_199_, lean_object* v_penalty_200_, lean_object* v___x_201_, lean_object* v___x_202_, lean_object* v_out_203_, lean_object* v_as_x27_204_, lean_object* v_b_205_, lean_object* v___y_206_){
_start:
{
lean_object* v_res_207_; 
v_res_207_ = lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___redArg(v_n_195_, v_a_196_, v_stale_197_, v_a_198_, v_price_199_, v_penalty_200_, v___x_201_, v___x_202_, v_out_203_, v_as_x27_204_, v_b_205_);
lean_dec(v_as_x27_204_);
lean_dec(v_price_199_);
lean_dec(v_stale_197_);
return v_res_207_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__4_spec__4___redArg(lean_object* v_n_208_, lean_object* v_bits_209_, lean_object* v_q_210_, lean_object* v_e_211_, lean_object* v_price_212_, lean_object* v_penalty_213_, lean_object* v___x_214_, lean_object* v_stale_215_, lean_object* v_a_216_, lean_object* v_out_217_, lean_object* v_schedules_218_, lean_object* v_as_x27_219_, lean_object* v_b_220_){
_start:
{
if (lean_obj_tag(v_as_x27_219_) == 0)
{
lean_object* v___x_222_; 
lean_dec_ref(v_out_217_);
lean_dec(v_a_216_);
lean_dec(v___x_214_);
lean_dec(v_penalty_213_);
lean_dec(v_n_208_);
v___x_222_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_222_, 0, v_b_220_);
return v___x_222_;
}
else
{
lean_object* v_head_223_; lean_object* v_tail_224_; lean_object* v___x_225_; lean_object* v___x_226_; lean_object* v___x_227_; 
v_head_223_ = lean_ctor_get(v_as_x27_219_, 0);
v_tail_224_ = lean_ctor_get(v_as_x27_219_, 1);
v___x_225_ = lean_box(0);
lean_inc_n(v_n_208_, 2);
v___x_226_ = lp_agiBlueprint_FullFrontier_f2Decode(v_n_208_, v_bits_209_, v_q_210_, v_e_211_, v_price_212_, v_penalty_213_, v___x_214_, v_head_223_);
lean_inc_ref(v_out_217_);
lean_inc(v___x_214_);
lean_inc(v_penalty_213_);
lean_inc(v_a_216_);
lean_inc(v_head_223_);
v___x_227_ = lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___redArg(v_n_208_, v_head_223_, v_stale_215_, v_a_216_, v_price_212_, v_penalty_213_, v___x_226_, v___x_214_, v_out_217_, v_schedules_218_, v___x_225_);
if (lean_obj_tag(v___x_227_) == 0)
{
lean_dec_ref_known(v___x_227_, 1);
v_as_x27_219_ = v_tail_224_;
v_b_220_ = v___x_225_;
goto _start;
}
else
{
lean_dec_ref(v_out_217_);
lean_dec(v_a_216_);
lean_dec(v___x_214_);
lean_dec(v_penalty_213_);
lean_dec(v_n_208_);
return v___x_227_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__4_spec__4___redArg___boxed(lean_object* v_n_229_, lean_object* v_bits_230_, lean_object* v_q_231_, lean_object* v_e_232_, lean_object* v_price_233_, lean_object* v_penalty_234_, lean_object* v___x_235_, lean_object* v_stale_236_, lean_object* v_a_237_, lean_object* v_out_238_, lean_object* v_schedules_239_, lean_object* v_as_x27_240_, lean_object* v_b_241_, lean_object* v___y_242_){
_start:
{
lean_object* v_res_243_; 
v_res_243_ = lp_agiBlueprint_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__4_spec__4___redArg(v_n_229_, v_bits_230_, v_q_231_, v_e_232_, v_price_233_, v_penalty_234_, v___x_235_, v_stale_236_, v_a_237_, v_out_238_, v_schedules_239_, v_as_x27_240_, v_b_241_);
lean_dec(v_as_x27_240_);
lean_dec(v_schedules_239_);
lean_dec(v_stale_236_);
lean_dec(v_price_233_);
lean_dec(v_e_232_);
lean_dec(v_q_231_);
lean_dec(v_bits_230_);
return v_res_243_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__4___redArg(lean_object* v_n_244_, lean_object* v_stale_245_, lean_object* v_a_246_, lean_object* v_bits_247_, lean_object* v_q_248_, lean_object* v_e_249_, lean_object* v_price_250_, lean_object* v_penalty_251_, lean_object* v___x_252_, lean_object* v_out_253_, lean_object* v_schedules_254_, lean_object* v_as_255_, lean_object* v_as_x27_256_, lean_object* v_b_257_){
_start:
{
if (lean_obj_tag(v_as_x27_256_) == 0)
{
lean_object* v___x_259_; 
lean_dec_ref(v_out_253_);
lean_dec(v___x_252_);
lean_dec(v_penalty_251_);
lean_dec(v_a_246_);
lean_dec(v_n_244_);
v___x_259_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_259_, 0, v_b_257_);
return v___x_259_;
}
else
{
lean_object* v_head_260_; lean_object* v_tail_261_; lean_object* v___x_262_; lean_object* v___x_263_; lean_object* v___x_264_; 
v_head_260_ = lean_ctor_get(v_as_x27_256_, 0);
v_tail_261_ = lean_ctor_get(v_as_x27_256_, 1);
v___x_262_ = lean_box(0);
lean_inc_n(v_n_244_, 2);
v___x_263_ = lp_agiBlueprint_FullFrontier_f2Decode(v_n_244_, v_bits_247_, v_q_248_, v_e_249_, v_price_250_, v_penalty_251_, v___x_252_, v_head_260_);
lean_inc_ref(v_out_253_);
lean_inc(v___x_252_);
lean_inc(v_penalty_251_);
lean_inc(v_a_246_);
lean_inc(v_head_260_);
v___x_264_ = lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___redArg(v_n_244_, v_head_260_, v_stale_245_, v_a_246_, v_price_250_, v_penalty_251_, v___x_263_, v___x_252_, v_out_253_, v_schedules_254_, v___x_262_);
if (lean_obj_tag(v___x_264_) == 0)
{
lean_object* v___x_265_; 
lean_dec_ref_known(v___x_264_, 1);
v___x_265_ = lp_agiBlueprint_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__4_spec__4___redArg(v_n_244_, v_bits_247_, v_q_248_, v_e_249_, v_price_250_, v_penalty_251_, v___x_252_, v_stale_245_, v_a_246_, v_out_253_, v_schedules_254_, v_tail_261_, v___x_262_);
return v___x_265_;
}
else
{
lean_dec_ref(v_out_253_);
lean_dec(v___x_252_);
lean_dec(v_penalty_251_);
lean_dec(v_a_246_);
lean_dec(v_n_244_);
return v___x_264_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__4___redArg___boxed(lean_object* v_n_266_, lean_object* v_stale_267_, lean_object* v_a_268_, lean_object* v_bits_269_, lean_object* v_q_270_, lean_object* v_e_271_, lean_object* v_price_272_, lean_object* v_penalty_273_, lean_object* v___x_274_, lean_object* v_out_275_, lean_object* v_schedules_276_, lean_object* v_as_277_, lean_object* v_as_x27_278_, lean_object* v_b_279_, lean_object* v___y_280_){
_start:
{
lean_object* v_res_281_; 
v_res_281_ = lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__4___redArg(v_n_266_, v_stale_267_, v_a_268_, v_bits_269_, v_q_270_, v_e_271_, v_price_272_, v_penalty_273_, v___x_274_, v_out_275_, v_schedules_276_, v_as_277_, v_as_x27_278_, v_b_279_);
lean_dec(v_as_x27_278_);
lean_dec(v_as_277_);
lean_dec(v_schedules_276_);
lean_dec(v_price_272_);
lean_dec(v_e_271_);
lean_dec(v_q_270_);
lean_dec(v_bits_269_);
lean_dec(v_stale_267_);
return v_res_281_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_grid_spec__5___redArg___lam__0(lean_object* v_i_282_, lean_object* v_i_283_){
_start:
{
uint8_t v___x_284_; 
v___x_284_ = l_Nat_testBit(v_i_282_, v_i_283_);
return v___x_284_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_grid_spec__5___redArg___lam__0___boxed(lean_object* v_i_285_, lean_object* v_i_286_){
_start:
{
uint8_t v_res_287_; lean_object* v_r_288_; 
v_res_287_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_grid_spec__5___redArg___lam__0(v_i_285_, v_i_286_);
lean_dec(v_i_286_);
lean_dec(v_i_285_);
v_r_288_ = lean_box(v_res_287_);
return v_r_288_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_grid_spec__5___redArg(lean_object* v_n_289_, lean_object* v_bits_290_, lean_object* v_stale_291_, lean_object* v_q_292_, lean_object* v_e_293_, lean_object* v_price_294_, lean_object* v_penalty_295_, lean_object* v_out_296_, lean_object* v_schedules_297_, lean_object* v_range_298_, lean_object* v_b_299_, lean_object* v_i_300_){
_start:
{
lean_object* v_stop_302_; lean_object* v_step_303_; uint8_t v___x_304_; 
v_stop_302_ = lean_ctor_get(v_range_298_, 1);
v_step_303_ = lean_ctor_get(v_range_298_, 2);
v___x_304_ = lean_nat_dec_lt(v_i_300_, v_stop_302_);
if (v___x_304_ == 0)
{
lean_object* v___x_305_; 
lean_dec(v_i_300_);
lean_dec_ref(v_out_296_);
lean_dec(v_penalty_295_);
lean_dec(v_n_289_);
v___x_305_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_305_, 0, v_b_299_);
return v___x_305_;
}
else
{
lean_object* v___f_306_; lean_object* v___x_307_; lean_object* v___x_308_; lean_object* v___x_309_; lean_object* v___x_310_; 
lean_inc_n(v_i_300_, 2);
v___f_306_ = lean_alloc_closure((void*)(lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_grid_spec__5___redArg___lam__0___boxed), 2, 1);
lean_closure_set(v___f_306_, 0, v_i_300_);
v___x_307_ = lean_box(0);
lean_inc_n(v_n_289_, 3);
v___x_308_ = lp_agiBlueprint_FullFrontier_f2Encode(v_n_289_, v_bits_290_, v___f_306_);
v___x_309_ = l_List_finRange(v_n_289_);
lean_inc_ref(v_out_296_);
lean_inc(v_penalty_295_);
v___x_310_ = lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__4___redArg(v_n_289_, v_stale_291_, v_i_300_, v_bits_290_, v_q_292_, v_e_293_, v_price_294_, v_penalty_295_, v___x_308_, v_out_296_, v_schedules_297_, v___x_309_, v___x_309_, v___x_307_);
lean_dec(v___x_309_);
if (lean_obj_tag(v___x_310_) == 0)
{
lean_object* v___x_311_; 
lean_dec_ref_known(v___x_310_, 1);
v___x_311_ = lean_nat_add(v_i_300_, v_step_303_);
lean_dec(v_i_300_);
v_b_299_ = v___x_307_;
v_i_300_ = v___x_311_;
goto _start;
}
else
{
lean_dec(v_i_300_);
lean_dec_ref(v_out_296_);
lean_dec(v_penalty_295_);
lean_dec(v_n_289_);
return v___x_310_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_grid_spec__5___redArg___boxed(lean_object* v_n_313_, lean_object* v_bits_314_, lean_object* v_stale_315_, lean_object* v_q_316_, lean_object* v_e_317_, lean_object* v_price_318_, lean_object* v_penalty_319_, lean_object* v_out_320_, lean_object* v_schedules_321_, lean_object* v_range_322_, lean_object* v_b_323_, lean_object* v_i_324_, lean_object* v___y_325_){
_start:
{
lean_object* v_res_326_; 
v_res_326_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_grid_spec__5___redArg(v_n_313_, v_bits_314_, v_stale_315_, v_q_316_, v_e_317_, v_price_318_, v_penalty_319_, v_out_320_, v_schedules_321_, v_range_322_, v_b_323_, v_i_324_);
lean_dec_ref(v_range_322_);
lean_dec(v_schedules_321_);
lean_dec(v_price_318_);
lean_dec(v_e_317_);
lean_dec(v_q_316_);
lean_dec(v_stale_315_);
lean_dec(v_bits_314_);
return v_res_326_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00ArchiveAudit_grid_spec__1(lean_object* v_q_327_, lean_object* v_a_328_, lean_object* v_a_329_){
_start:
{
if (lean_obj_tag(v_a_328_) == 0)
{
lean_object* v___x_330_; 
lean_dec(v_q_327_);
v___x_330_ = l_List_reverse___redArg(v_a_329_);
return v___x_330_;
}
else
{
lean_object* v_head_331_; lean_object* v_tail_332_; lean_object* v___x_334_; uint8_t v_isShared_335_; uint8_t v_isSharedCheck_341_; 
v_head_331_ = lean_ctor_get(v_a_328_, 0);
v_tail_332_ = lean_ctor_get(v_a_328_, 1);
v_isSharedCheck_341_ = !lean_is_exclusive(v_a_328_);
if (v_isSharedCheck_341_ == 0)
{
v___x_334_ = v_a_328_;
v_isShared_335_ = v_isSharedCheck_341_;
goto v_resetjp_333_;
}
else
{
lean_inc(v_tail_332_);
lean_inc(v_head_331_);
lean_dec(v_a_328_);
v___x_334_ = lean_box(0);
v_isShared_335_ = v_isSharedCheck_341_;
goto v_resetjp_333_;
}
v_resetjp_333_:
{
lean_object* v___x_336_; lean_object* v___x_338_; 
lean_inc(v_q_327_);
v___x_336_ = lp_agiBlueprint_ArchiveAudit_maskBits(v_q_327_, v_head_331_);
if (v_isShared_335_ == 0)
{
lean_ctor_set(v___x_334_, 1, v_a_329_);
lean_ctor_set(v___x_334_, 0, v___x_336_);
v___x_338_ = v___x_334_;
goto v_reusejp_337_;
}
else
{
lean_object* v_reuseFailAlloc_340_; 
v_reuseFailAlloc_340_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_340_, 0, v___x_336_);
lean_ctor_set(v_reuseFailAlloc_340_, 1, v_a_329_);
v___x_338_ = v_reuseFailAlloc_340_;
goto v_reusejp_337_;
}
v_reusejp_337_:
{
v_a_328_ = v_tail_332_;
v_a_329_ = v___x_338_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_grid(lean_object* v_out_345_, lean_object* v_n_346_, lean_object* v_bits_347_, lean_object* v_q_348_, lean_object* v_e_349_, lean_object* v_price_350_, lean_object* v_penalty_351_, lean_object* v_stale_352_){
_start:
{
uint8_t v___y_358_; lean_object* v___x_384_; uint8_t v___x_385_; 
v___x_384_ = lean_unsigned_to_nat(0u);
v___x_385_ = lean_nat_dec_eq(v_n_346_, v___x_384_);
if (v___x_385_ == 0)
{
lean_object* v___x_386_; uint8_t v___x_387_; 
v___x_386_ = lean_unsigned_to_nat(16u);
v___x_387_ = lean_nat_dec_lt(v___x_386_, v_n_346_);
v___y_358_ = v___x_387_;
goto v___jp_357_;
}
else
{
v___y_358_ = v___x_385_;
goto v___jp_357_;
}
v___jp_354_:
{
lean_object* v___x_355_; lean_object* v___x_356_; 
v___x_355_ = ((lean_object*)(lp_agiBlueprint_ArchiveAudit_grid___closed__1));
v___x_356_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_356_, 0, v___x_355_);
return v___x_356_;
}
v___jp_357_:
{
if (v___y_358_ == 0)
{
lean_object* v___x_359_; uint8_t v___x_360_; 
v___x_359_ = lean_unsigned_to_nat(10u);
v___x_360_ = lean_nat_dec_lt(v___x_359_, v_q_348_);
if (v___x_360_ == 0)
{
lean_object* v___x_361_; uint8_t v___x_362_; 
v___x_361_ = lean_unsigned_to_nat(32u);
v___x_362_ = lean_nat_dec_lt(v___x_361_, v_bits_347_);
if (v___x_362_ == 0)
{
lean_object* v___x_363_; uint8_t v___x_364_; 
v___x_363_ = lean_unsigned_to_nat(1u);
v___x_364_ = lean_nat_dec_lt(v___x_363_, v_stale_352_);
if (v___x_364_ == 0)
{
lean_object* v___x_365_; lean_object* v___x_366_; lean_object* v___x_367_; lean_object* v___x_368_; lean_object* v___x_369_; lean_object* v_schedules_370_; lean_object* v___x_371_; lean_object* v___x_372_; lean_object* v___x_373_; lean_object* v___x_374_; lean_object* v___x_375_; 
v___x_365_ = lean_unsigned_to_nat(2u);
v___x_366_ = lean_nat_pow(v___x_365_, v_q_348_);
v___x_367_ = l_List_range(v___x_366_);
v___x_368_ = lean_box(0);
lean_inc(v_q_348_);
v___x_369_ = lp_agiBlueprint_List_mapTR_loop___at___00ArchiveAudit_grid_spec__1(v_q_348_, v___x_367_, v___x_368_);
v_schedules_370_ = lp_agiBlueprint_List_filterTR_loop___at___00ArchiveAudit_grid_spec__2(v_e_349_, v___x_369_, v___x_368_);
v___x_371_ = lean_unsigned_to_nat(0u);
v___x_372_ = lean_nat_pow(v___x_365_, v_n_346_);
v___x_373_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_373_, 0, v___x_371_);
lean_ctor_set(v___x_373_, 1, v___x_372_);
lean_ctor_set(v___x_373_, 2, v___x_363_);
v___x_374_ = lean_box(0);
v___x_375_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_grid_spec__5___redArg(v_n_346_, v_bits_347_, v_stale_352_, v_q_348_, v_e_349_, v_price_350_, v_penalty_351_, v_out_345_, v_schedules_370_, v___x_373_, v___x_374_, v___x_371_);
lean_dec_ref_known(v___x_373_, 3);
lean_dec(v_schedules_370_);
lean_dec(v_q_348_);
if (lean_obj_tag(v___x_375_) == 0)
{
lean_object* v___x_377_; uint8_t v_isShared_378_; uint8_t v_isSharedCheck_382_; 
v_isSharedCheck_382_ = !lean_is_exclusive(v___x_375_);
if (v_isSharedCheck_382_ == 0)
{
lean_object* v_unused_383_; 
v_unused_383_ = lean_ctor_get(v___x_375_, 0);
lean_dec(v_unused_383_);
v___x_377_ = v___x_375_;
v_isShared_378_ = v_isSharedCheck_382_;
goto v_resetjp_376_;
}
else
{
lean_dec(v___x_375_);
v___x_377_ = lean_box(0);
v_isShared_378_ = v_isSharedCheck_382_;
goto v_resetjp_376_;
}
v_resetjp_376_:
{
lean_object* v___x_380_; 
if (v_isShared_378_ == 0)
{
lean_ctor_set(v___x_377_, 0, v___x_374_);
v___x_380_ = v___x_377_;
goto v_reusejp_379_;
}
else
{
lean_object* v_reuseFailAlloc_381_; 
v_reuseFailAlloc_381_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_381_, 0, v___x_374_);
v___x_380_ = v_reuseFailAlloc_381_;
goto v_reusejp_379_;
}
v_reusejp_379_:
{
return v___x_380_;
}
}
}
else
{
return v___x_375_;
}
}
else
{
lean_dec(v_penalty_351_);
lean_dec(v_q_348_);
lean_dec(v_n_346_);
lean_dec_ref(v_out_345_);
goto v___jp_354_;
}
}
else
{
lean_dec(v_penalty_351_);
lean_dec(v_q_348_);
lean_dec(v_n_346_);
lean_dec_ref(v_out_345_);
goto v___jp_354_;
}
}
else
{
lean_dec(v_penalty_351_);
lean_dec(v_q_348_);
lean_dec(v_n_346_);
lean_dec_ref(v_out_345_);
goto v___jp_354_;
}
}
else
{
lean_dec(v_penalty_351_);
lean_dec(v_q_348_);
lean_dec(v_n_346_);
lean_dec_ref(v_out_345_);
goto v___jp_354_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_grid___boxed(lean_object* v_out_388_, lean_object* v_n_389_, lean_object* v_bits_390_, lean_object* v_q_391_, lean_object* v_e_392_, lean_object* v_price_393_, lean_object* v_penalty_394_, lean_object* v_stale_395_, lean_object* v_a_396_){
_start:
{
lean_object* v_res_397_; 
v_res_397_ = lp_agiBlueprint_ArchiveAudit_grid(v_out_388_, v_n_389_, v_bits_390_, v_q_391_, v_e_392_, v_price_393_, v_penalty_394_, v_stale_395_);
lean_dec(v_stale_395_);
lean_dec(v_price_393_);
lean_dec(v_e_392_);
lean_dec(v_bits_390_);
return v_res_397_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3(lean_object* v_n_398_, lean_object* v_a_399_, lean_object* v_stale_400_, lean_object* v_a_401_, lean_object* v_price_402_, lean_object* v_penalty_403_, lean_object* v___x_404_, lean_object* v___x_405_, lean_object* v_out_406_, lean_object* v_as_407_, lean_object* v_as_x27_408_, lean_object* v_b_409_, lean_object* v_a_410_){
_start:
{
lean_object* v___x_412_; 
v___x_412_ = lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___redArg(v_n_398_, v_a_399_, v_stale_400_, v_a_401_, v_price_402_, v_penalty_403_, v___x_404_, v___x_405_, v_out_406_, v_as_x27_408_, v_b_409_);
return v___x_412_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___boxed(lean_object* v_n_413_, lean_object* v_a_414_, lean_object* v_stale_415_, lean_object* v_a_416_, lean_object* v_price_417_, lean_object* v_penalty_418_, lean_object* v___x_419_, lean_object* v___x_420_, lean_object* v_out_421_, lean_object* v_as_422_, lean_object* v_as_x27_423_, lean_object* v_b_424_, lean_object* v_a_425_, lean_object* v___y_426_){
_start:
{
lean_object* v_res_427_; 
v_res_427_ = lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3(v_n_413_, v_a_414_, v_stale_415_, v_a_416_, v_price_417_, v_penalty_418_, v___x_419_, v___x_420_, v_out_421_, v_as_422_, v_as_x27_423_, v_b_424_, v_a_425_);
lean_dec(v_as_x27_423_);
lean_dec(v_as_422_);
lean_dec(v_price_417_);
lean_dec(v_stale_415_);
return v_res_427_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__4(lean_object* v_n_428_, lean_object* v_stale_429_, lean_object* v_a_430_, lean_object* v_bits_431_, lean_object* v_q_432_, lean_object* v_e_433_, lean_object* v_price_434_, lean_object* v_penalty_435_, lean_object* v___x_436_, lean_object* v_out_437_, lean_object* v_schedules_438_, lean_object* v_as_439_, lean_object* v_as_x27_440_, lean_object* v_b_441_, lean_object* v_a_442_){
_start:
{
lean_object* v___x_444_; 
v___x_444_ = lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__4___redArg(v_n_428_, v_stale_429_, v_a_430_, v_bits_431_, v_q_432_, v_e_433_, v_price_434_, v_penalty_435_, v___x_436_, v_out_437_, v_schedules_438_, v_as_439_, v_as_x27_440_, v_b_441_);
return v___x_444_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__4___boxed(lean_object* v_n_445_, lean_object* v_stale_446_, lean_object* v_a_447_, lean_object* v_bits_448_, lean_object* v_q_449_, lean_object* v_e_450_, lean_object* v_price_451_, lean_object* v_penalty_452_, lean_object* v___x_453_, lean_object* v_out_454_, lean_object* v_schedules_455_, lean_object* v_as_456_, lean_object* v_as_x27_457_, lean_object* v_b_458_, lean_object* v_a_459_, lean_object* v___y_460_){
_start:
{
lean_object* v_res_461_; 
v_res_461_ = lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__4(v_n_445_, v_stale_446_, v_a_447_, v_bits_448_, v_q_449_, v_e_450_, v_price_451_, v_penalty_452_, v___x_453_, v_out_454_, v_schedules_455_, v_as_456_, v_as_x27_457_, v_b_458_, v_a_459_);
lean_dec(v_as_x27_457_);
lean_dec(v_as_456_);
lean_dec(v_schedules_455_);
lean_dec(v_price_451_);
lean_dec(v_e_450_);
lean_dec(v_q_449_);
lean_dec(v_bits_448_);
lean_dec(v_stale_446_);
return v_res_461_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_grid_spec__5(lean_object* v_n_462_, lean_object* v_bits_463_, lean_object* v_stale_464_, lean_object* v_q_465_, lean_object* v_e_466_, lean_object* v_price_467_, lean_object* v_penalty_468_, lean_object* v_out_469_, lean_object* v_schedules_470_, lean_object* v_range_471_, lean_object* v_b_472_, lean_object* v_i_473_, lean_object* v_hs_474_, lean_object* v_hl_475_){
_start:
{
lean_object* v___x_477_; 
v___x_477_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_grid_spec__5___redArg(v_n_462_, v_bits_463_, v_stale_464_, v_q_465_, v_e_466_, v_price_467_, v_penalty_468_, v_out_469_, v_schedules_470_, v_range_471_, v_b_472_, v_i_473_);
return v___x_477_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_grid_spec__5___boxed(lean_object* v_n_478_, lean_object* v_bits_479_, lean_object* v_stale_480_, lean_object* v_q_481_, lean_object* v_e_482_, lean_object* v_price_483_, lean_object* v_penalty_484_, lean_object* v_out_485_, lean_object* v_schedules_486_, lean_object* v_range_487_, lean_object* v_b_488_, lean_object* v_i_489_, lean_object* v_hs_490_, lean_object* v_hl_491_, lean_object* v___y_492_){
_start:
{
lean_object* v_res_493_; 
v_res_493_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_grid_spec__5(v_n_478_, v_bits_479_, v_stale_480_, v_q_481_, v_e_482_, v_price_483_, v_penalty_484_, v_out_485_, v_schedules_486_, v_range_487_, v_b_488_, v_i_489_, v_hs_490_, v_hl_491_);
lean_dec_ref(v_range_487_);
lean_dec(v_schedules_486_);
lean_dec(v_price_483_);
lean_dec(v_e_482_);
lean_dec(v_q_481_);
lean_dec(v_stale_480_);
lean_dec(v_bits_479_);
return v_res_493_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__4_spec__4(lean_object* v_n_494_, lean_object* v_bits_495_, lean_object* v_q_496_, lean_object* v_e_497_, lean_object* v_price_498_, lean_object* v_penalty_499_, lean_object* v___x_500_, lean_object* v_stale_501_, lean_object* v_a_502_, lean_object* v_out_503_, lean_object* v_schedules_504_, lean_object* v_as_505_, lean_object* v_as_x27_506_, lean_object* v_b_507_, lean_object* v_a_508_){
_start:
{
lean_object* v___x_510_; 
v___x_510_ = lp_agiBlueprint_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__4_spec__4___redArg(v_n_494_, v_bits_495_, v_q_496_, v_e_497_, v_price_498_, v_penalty_499_, v___x_500_, v_stale_501_, v_a_502_, v_out_503_, v_schedules_504_, v_as_x27_506_, v_b_507_);
return v___x_510_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__4_spec__4___boxed(lean_object* v_n_511_, lean_object* v_bits_512_, lean_object* v_q_513_, lean_object* v_e_514_, lean_object* v_price_515_, lean_object* v_penalty_516_, lean_object* v___x_517_, lean_object* v_stale_518_, lean_object* v_a_519_, lean_object* v_out_520_, lean_object* v_schedules_521_, lean_object* v_as_522_, lean_object* v_as_x27_523_, lean_object* v_b_524_, lean_object* v_a_525_, lean_object* v___y_526_){
_start:
{
lean_object* v_res_527_; 
v_res_527_ = lp_agiBlueprint_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__4_spec__4(v_n_511_, v_bits_512_, v_q_513_, v_e_514_, v_price_515_, v_penalty_516_, v___x_517_, v_stale_518_, v_a_519_, v_out_520_, v_schedules_521_, v_as_522_, v_as_x27_523_, v_b_524_, v_a_525_);
lean_dec(v_as_x27_523_);
lean_dec(v_as_522_);
lean_dec(v_schedules_521_);
lean_dec(v_stale_518_);
lean_dec(v_price_515_);
lean_dec(v_e_514_);
lean_dec(v_q_513_);
lean_dec(v_bits_512_);
return v_res_527_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_chain___redArg___lam__0___boxed(lean_object* v_n_530_, lean_object* v_x_531_){
_start:
{
lean_object* v_res_532_; 
v_res_532_ = lp_agiBlueprint_ArchiveAudit_chain___redArg___lam__0(v_n_530_, v_x_531_);
lean_dec(v_x_531_);
lean_dec(v_n_530_);
return v_res_532_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_chain___redArg(lean_object* v_x_533_){
_start:
{
lean_object* v_zero_534_; uint8_t v_isZero_535_; 
v_zero_534_ = lean_unsigned_to_nat(0u);
v_isZero_535_ = lean_nat_dec_eq(v_x_533_, v_zero_534_);
if (v_isZero_535_ == 1)
{
lean_object* v___x_536_; 
v___x_536_ = ((lean_object*)(lp_agiBlueprint_ArchiveAudit_chain___redArg___closed__0));
return v___x_536_;
}
else
{
lean_object* v_one_537_; lean_object* v_n_538_; lean_object* v___f_539_; lean_object* v___x_540_; 
v_one_537_ = lean_unsigned_to_nat(1u);
v_n_538_ = lean_nat_sub(v_x_533_, v_one_537_);
v___f_539_ = lean_alloc_closure((void*)(lp_agiBlueprint_ArchiveAudit_chain___redArg___lam__0___boxed), 2, 1);
lean_closure_set(v___f_539_, 0, v_n_538_);
v___x_540_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_540_, 0, v___f_539_);
return v___x_540_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_chain___redArg___lam__0(lean_object* v_n_541_, lean_object* v_x_542_){
_start:
{
lean_object* v___x_543_; 
v___x_543_ = lp_agiBlueprint_ArchiveAudit_chain___redArg(v_n_541_);
return v___x_543_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_chain___redArg___boxed(lean_object* v_x_544_){
_start:
{
lean_object* v_res_545_; 
v_res_545_ = lp_agiBlueprint_ArchiveAudit_chain___redArg(v_x_544_);
lean_dec(v_x_544_);
return v_res_545_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_chain(lean_object* v_n_546_, lean_object* v_x_547_){
_start:
{
lean_object* v___x_548_; 
v___x_548_ = lp_agiBlueprint_ArchiveAudit_chain___redArg(v_x_547_);
return v___x_548_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_chain___boxed(lean_object* v_n_549_, lean_object* v_x_550_){
_start:
{
lean_object* v_res_551_; 
v_res_551_ = lp_agiBlueprint_ArchiveAudit_chain(v_n_549_, v_x_550_);
lean_dec(v_x_550_);
lean_dec(v_n_549_);
return v_res_551_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___redArg___lam__0(lean_object* v_x_552_){
_start:
{
uint8_t v___x_553_; 
v___x_553_ = 0;
return v___x_553_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___redArg___lam__0___boxed(lean_object* v_x_554_){
_start:
{
uint8_t v_res_555_; lean_object* v_r_556_; 
v_res_555_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___redArg___lam__0(v_x_554_);
lean_dec(v_x_554_);
v_r_556_ = lean_box(v_res_555_);
return v_r_556_;
}
}
static lean_object* _init_lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___redArg___closed__1(void){
_start:
{
lean_object* v___x_558_; lean_object* v___x_559_; lean_object* v___x_560_; 
v___x_558_ = lean_unsigned_to_nat(2u);
v___x_559_ = lean_unsigned_to_nat(0u);
v___x_560_ = lean_nat_mod(v___x_559_, v___x_558_);
return v___x_560_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___redArg(lean_object* v_a_561_, lean_object* v_a_562_, lean_object* v_a_563_, lean_object* v_out_564_, lean_object* v_range_565_, lean_object* v_b_566_, lean_object* v_i_567_){
_start:
{
lean_object* v_stop_569_; lean_object* v_step_570_; uint8_t v___x_571_; 
v_stop_569_ = lean_ctor_get(v_range_565_, 1);
v_step_570_ = lean_ctor_get(v_range_565_, 2);
v___x_571_ = lean_nat_dec_lt(v_i_567_, v_stop_569_);
if (v___x_571_ == 0)
{
lean_object* v___x_572_; 
lean_dec(v_i_567_);
lean_dec_ref(v_out_564_);
lean_dec(v_a_563_);
lean_dec(v_a_562_);
lean_dec(v_a_561_);
v___x_572_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_572_, 0, v_b_566_);
return v___x_572_;
}
else
{
lean_object* v___f_573_; lean_object* v___x_574_; lean_object* v___x_575_; lean_object* v___x_576_; lean_object* v___x_577_; lean_object* v___x_578_; lean_object* v___x_579_; lean_object* v___x_580_; lean_object* v___x_581_; lean_object* v___x_582_; lean_object* v___x_583_; lean_object* v___x_584_; lean_object* v___x_585_; lean_object* v___x_586_; lean_object* v___x_587_; lean_object* v___x_588_; lean_object* v___x_589_; lean_object* v___x_590_; lean_object* v___x_591_; lean_object* v___x_592_; lean_object* v___x_593_; lean_object* v___x_594_; 
v___f_573_ = ((lean_object*)(lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___redArg___closed__0));
v___x_574_ = lean_unsigned_to_nat(2u);
v___x_575_ = lean_obj_once(&lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___redArg___closed__1, &lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___redArg___closed__1_once, _init_lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___redArg___closed__1);
v___x_576_ = lean_unsigned_to_nat(7u);
lean_inc_n(v_a_562_, 2);
lean_inc_n(v_a_561_, 2);
v___x_577_ = lp_agiBlueprint_ArchiveAudit_maskBits(v_a_561_, v_a_562_);
v___x_578_ = lp_agiBlueprint_ArchiveAudit_chain___redArg(v_i_567_);
v___x_579_ = lp_agiBlueprint_FullFrontier_runRetry(v___x_574_, v___f_573_, v___x_575_, v_a_563_, v___x_576_, v___x_577_, v___x_578_);
lean_dec(v___x_577_);
v___x_580_ = l_Nat_reprFast(v_a_561_);
v___x_581_ = ((lean_object*)(lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___redArg___closed__1));
v___x_582_ = lean_string_append(v___x_580_, v___x_581_);
lean_inc(v_a_563_);
v___x_583_ = l_Nat_reprFast(v_a_563_);
v___x_584_ = lean_string_append(v___x_582_, v___x_583_);
lean_dec_ref(v___x_583_);
v___x_585_ = lean_string_append(v___x_584_, v___x_581_);
v___x_586_ = l_Nat_reprFast(v_a_562_);
v___x_587_ = lean_string_append(v___x_585_, v___x_586_);
lean_dec_ref(v___x_586_);
v___x_588_ = lean_string_append(v___x_587_, v___x_581_);
lean_inc(v_i_567_);
v___x_589_ = l_Nat_reprFast(v_i_567_);
v___x_590_ = lean_string_append(v___x_588_, v___x_589_);
lean_dec_ref(v___x_589_);
v___x_591_ = lean_string_append(v___x_590_, v___x_581_);
v___x_592_ = lp_agiBlueprint_ArchiveAudit_costField(v___x_579_);
v___x_593_ = lean_string_append(v___x_591_, v___x_592_);
lean_dec_ref(v___x_592_);
lean_inc_ref(v_out_564_);
v___x_594_ = l_IO_FS_Stream_putStrLn(v_out_564_, v___x_593_);
if (lean_obj_tag(v___x_594_) == 0)
{
lean_object* v___x_595_; lean_object* v___x_596_; 
lean_dec_ref_known(v___x_594_, 1);
v___x_595_ = lean_box(0);
v___x_596_ = lean_nat_add(v_i_567_, v_step_570_);
lean_dec(v_i_567_);
v_b_566_ = v___x_595_;
v_i_567_ = v___x_596_;
goto _start;
}
else
{
lean_dec(v_i_567_);
lean_dec_ref(v_out_564_);
lean_dec(v_a_563_);
lean_dec(v_a_562_);
lean_dec(v_a_561_);
return v___x_594_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___redArg___boxed(lean_object* v_a_598_, lean_object* v_a_599_, lean_object* v_a_600_, lean_object* v_out_601_, lean_object* v_range_602_, lean_object* v_b_603_, lean_object* v_i_604_, lean_object* v___y_605_){
_start:
{
lean_object* v_res_606_; 
v_res_606_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___redArg(v_a_598_, v_a_599_, v_a_600_, v_out_601_, v_range_602_, v_b_603_, v_i_604_);
lean_dec_ref(v_range_602_);
return v_res_606_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__1___redArg(lean_object* v_a_607_, lean_object* v_a_608_, lean_object* v_out_609_, lean_object* v_range_610_, lean_object* v_b_611_, lean_object* v_i_612_){
_start:
{
lean_object* v_stop_614_; lean_object* v_step_615_; uint8_t v___x_616_; 
v_stop_614_ = lean_ctor_get(v_range_610_, 1);
v_step_615_ = lean_ctor_get(v_range_610_, 2);
v___x_616_ = lean_nat_dec_lt(v_i_612_, v_stop_614_);
if (v___x_616_ == 0)
{
lean_object* v___x_617_; 
lean_dec(v_i_612_);
lean_dec_ref(v_out_609_);
lean_dec(v_a_608_);
lean_dec(v_a_607_);
v___x_617_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_617_, 0, v_b_611_);
return v___x_617_;
}
else
{
lean_object* v___x_618_; lean_object* v___x_619_; lean_object* v___x_620_; lean_object* v___x_621_; lean_object* v___x_622_; lean_object* v___x_623_; lean_object* v___x_624_; 
v___x_618_ = lean_unsigned_to_nat(2u);
v___x_619_ = lean_unsigned_to_nat(0u);
v___x_620_ = lean_box(0);
v___x_621_ = lean_unsigned_to_nat(1u);
v___x_622_ = lean_nat_add(v_a_607_, v___x_618_);
v___x_623_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_623_, 0, v___x_619_);
lean_ctor_set(v___x_623_, 1, v___x_622_);
lean_ctor_set(v___x_623_, 2, v___x_621_);
lean_inc_ref(v_out_609_);
lean_inc(v_a_608_);
lean_inc(v_i_612_);
lean_inc(v_a_607_);
v___x_624_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___redArg(v_a_607_, v_i_612_, v_a_608_, v_out_609_, v___x_623_, v___x_620_, v___x_619_);
lean_dec_ref_known(v___x_623_, 3);
if (lean_obj_tag(v___x_624_) == 0)
{
lean_object* v___x_625_; 
lean_dec_ref_known(v___x_624_, 1);
v___x_625_ = lean_nat_add(v_i_612_, v_step_615_);
lean_dec(v_i_612_);
v_b_611_ = v___x_620_;
v_i_612_ = v___x_625_;
goto _start;
}
else
{
lean_dec(v_i_612_);
lean_dec_ref(v_out_609_);
lean_dec(v_a_608_);
lean_dec(v_a_607_);
return v___x_624_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__1___redArg___boxed(lean_object* v_a_627_, lean_object* v_a_628_, lean_object* v_out_629_, lean_object* v_range_630_, lean_object* v_b_631_, lean_object* v_i_632_, lean_object* v___y_633_){
_start:
{
lean_object* v_res_634_; 
v_res_634_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__1___redArg(v_a_627_, v_a_628_, v_out_629_, v_range_630_, v_b_631_, v_i_632_);
lean_dec_ref(v_range_630_);
return v_res_634_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_controls_spec__2___redArg(lean_object* v_a_635_, lean_object* v_out_636_, lean_object* v_as_x27_637_, lean_object* v_b_638_){
_start:
{
if (lean_obj_tag(v_as_x27_637_) == 0)
{
lean_object* v___x_640_; 
lean_dec_ref(v_out_636_);
lean_dec(v_a_635_);
v___x_640_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_640_, 0, v_b_638_);
return v___x_640_;
}
else
{
lean_object* v_head_641_; lean_object* v_tail_642_; lean_object* v___x_643_; lean_object* v___x_644_; lean_object* v___x_645_; lean_object* v___x_646_; lean_object* v___x_647_; lean_object* v___x_648_; lean_object* v___x_649_; 
v_head_641_ = lean_ctor_get(v_as_x27_637_, 0);
v_tail_642_ = lean_ctor_get(v_as_x27_637_, 1);
v___x_643_ = lean_unsigned_to_nat(2u);
v___x_644_ = lean_unsigned_to_nat(0u);
v___x_645_ = lean_box(0);
v___x_646_ = lean_unsigned_to_nat(1u);
v___x_647_ = lean_nat_pow(v___x_643_, v_a_635_);
v___x_648_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_648_, 0, v___x_644_);
lean_ctor_set(v___x_648_, 1, v___x_647_);
lean_ctor_set(v___x_648_, 2, v___x_646_);
lean_inc_ref(v_out_636_);
lean_inc(v_head_641_);
lean_inc(v_a_635_);
v___x_649_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__1___redArg(v_a_635_, v_head_641_, v_out_636_, v___x_648_, v___x_645_, v___x_644_);
lean_dec_ref_known(v___x_648_, 3);
if (lean_obj_tag(v___x_649_) == 0)
{
lean_dec_ref_known(v___x_649_, 1);
v_as_x27_637_ = v_tail_642_;
v_b_638_ = v___x_645_;
goto _start;
}
else
{
lean_dec_ref(v_out_636_);
lean_dec(v_a_635_);
return v___x_649_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_controls_spec__2___redArg___boxed(lean_object* v_a_651_, lean_object* v_out_652_, lean_object* v_as_x27_653_, lean_object* v_b_654_, lean_object* v___y_655_){
_start:
{
lean_object* v_res_656_; 
v_res_656_ = lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_controls_spec__2___redArg(v_a_651_, v_out_652_, v_as_x27_653_, v_b_654_);
lean_dec(v_as_x27_653_);
return v_res_656_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__3___redArg(lean_object* v_out_663_, lean_object* v_range_664_, lean_object* v_b_665_, lean_object* v_i_666_){
_start:
{
lean_object* v_stop_668_; lean_object* v_step_669_; uint8_t v___x_670_; 
v_stop_668_ = lean_ctor_get(v_range_664_, 1);
v_step_669_ = lean_ctor_get(v_range_664_, 2);
v___x_670_ = lean_nat_dec_lt(v_i_666_, v_stop_668_);
if (v___x_670_ == 0)
{
lean_object* v___x_671_; 
lean_dec(v_i_666_);
lean_dec_ref(v_out_663_);
v___x_671_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_671_, 0, v_b_665_);
return v___x_671_;
}
else
{
lean_object* v___x_672_; lean_object* v___x_673_; lean_object* v___x_674_; 
v___x_672_ = lean_box(0);
v___x_673_ = ((lean_object*)(lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__3___redArg___closed__1));
lean_inc_ref(v_out_663_);
lean_inc(v_i_666_);
v___x_674_ = lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_controls_spec__2___redArg(v_i_666_, v_out_663_, v___x_673_, v___x_672_);
if (lean_obj_tag(v___x_674_) == 0)
{
lean_object* v___x_675_; 
lean_dec_ref_known(v___x_674_, 1);
v___x_675_ = lean_nat_add(v_i_666_, v_step_669_);
lean_dec(v_i_666_);
v_b_665_ = v___x_672_;
v_i_666_ = v___x_675_;
goto _start;
}
else
{
lean_dec(v_i_666_);
lean_dec_ref(v_out_663_);
return v___x_674_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__3___redArg___boxed(lean_object* v_out_677_, lean_object* v_range_678_, lean_object* v_b_679_, lean_object* v_i_680_, lean_object* v___y_681_){
_start:
{
lean_object* v_res_682_; 
v_res_682_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__3___redArg(v_out_677_, v_range_678_, v_b_679_, v_i_680_);
lean_dec_ref(v_range_678_);
return v_res_682_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_controls(lean_object* v_out_687_){
_start:
{
lean_object* v___x_689_; lean_object* v___x_690_; lean_object* v___x_691_; lean_object* v___x_692_; 
v___x_689_ = lean_unsigned_to_nat(0u);
v___x_690_ = ((lean_object*)(lp_agiBlueprint_ArchiveAudit_controls___closed__0));
v___x_691_ = lean_box(0);
v___x_692_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__3___redArg(v_out_687_, v___x_690_, v___x_691_, v___x_689_);
if (lean_obj_tag(v___x_692_) == 0)
{
lean_object* v___x_694_; uint8_t v_isShared_695_; uint8_t v_isSharedCheck_699_; 
v_isSharedCheck_699_ = !lean_is_exclusive(v___x_692_);
if (v_isSharedCheck_699_ == 0)
{
lean_object* v_unused_700_; 
v_unused_700_ = lean_ctor_get(v___x_692_, 0);
lean_dec(v_unused_700_);
v___x_694_ = v___x_692_;
v_isShared_695_ = v_isSharedCheck_699_;
goto v_resetjp_693_;
}
else
{
lean_dec(v___x_692_);
v___x_694_ = lean_box(0);
v_isShared_695_ = v_isSharedCheck_699_;
goto v_resetjp_693_;
}
v_resetjp_693_:
{
lean_object* v___x_697_; 
if (v_isShared_695_ == 0)
{
lean_ctor_set(v___x_694_, 0, v___x_691_);
v___x_697_ = v___x_694_;
goto v_reusejp_696_;
}
else
{
lean_object* v_reuseFailAlloc_698_; 
v_reuseFailAlloc_698_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_698_, 0, v___x_691_);
v___x_697_ = v_reuseFailAlloc_698_;
goto v_reusejp_696_;
}
v_reusejp_696_:
{
return v___x_697_;
}
}
}
else
{
return v___x_692_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchiveAudit_controls___boxed(lean_object* v_out_701_, lean_object* v_a_702_){
_start:
{
lean_object* v_res_703_; 
v_res_703_ = lp_agiBlueprint_ArchiveAudit_controls(v_out_701_);
return v_res_703_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0(lean_object* v_a_704_, lean_object* v_a_705_, lean_object* v_a_706_, lean_object* v_out_707_, lean_object* v_range_708_, lean_object* v_b_709_, lean_object* v_i_710_, lean_object* v_hs_711_, lean_object* v_hl_712_){
_start:
{
lean_object* v___x_714_; 
v___x_714_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___redArg(v_a_704_, v_a_705_, v_a_706_, v_out_707_, v_range_708_, v_b_709_, v_i_710_);
return v___x_714_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0___boxed(lean_object* v_a_715_, lean_object* v_a_716_, lean_object* v_a_717_, lean_object* v_out_718_, lean_object* v_range_719_, lean_object* v_b_720_, lean_object* v_i_721_, lean_object* v_hs_722_, lean_object* v_hl_723_, lean_object* v___y_724_){
_start:
{
lean_object* v_res_725_; 
v_res_725_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__0(v_a_715_, v_a_716_, v_a_717_, v_out_718_, v_range_719_, v_b_720_, v_i_721_, v_hs_722_, v_hl_723_);
lean_dec_ref(v_range_719_);
return v_res_725_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__1(lean_object* v_a_726_, lean_object* v_a_727_, lean_object* v_out_728_, lean_object* v_range_729_, lean_object* v_b_730_, lean_object* v_i_731_, lean_object* v_hs_732_, lean_object* v_hl_733_){
_start:
{
lean_object* v___x_735_; 
v___x_735_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__1___redArg(v_a_726_, v_a_727_, v_out_728_, v_range_729_, v_b_730_, v_i_731_);
return v___x_735_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__1___boxed(lean_object* v_a_736_, lean_object* v_a_737_, lean_object* v_out_738_, lean_object* v_range_739_, lean_object* v_b_740_, lean_object* v_i_741_, lean_object* v_hs_742_, lean_object* v_hl_743_, lean_object* v___y_744_){
_start:
{
lean_object* v_res_745_; 
v_res_745_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__1(v_a_736_, v_a_737_, v_out_738_, v_range_739_, v_b_740_, v_i_741_, v_hs_742_, v_hl_743_);
lean_dec_ref(v_range_739_);
return v_res_745_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_controls_spec__2(lean_object* v_a_746_, lean_object* v_out_747_, lean_object* v_as_748_, lean_object* v_as_x27_749_, lean_object* v_b_750_, lean_object* v_a_751_){
_start:
{
lean_object* v___x_753_; 
v___x_753_ = lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_controls_spec__2___redArg(v_a_746_, v_out_747_, v_as_x27_749_, v_b_750_);
return v___x_753_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_controls_spec__2___boxed(lean_object* v_a_754_, lean_object* v_out_755_, lean_object* v_as_756_, lean_object* v_as_x27_757_, lean_object* v_b_758_, lean_object* v_a_759_, lean_object* v___y_760_){
_start:
{
lean_object* v_res_761_; 
v_res_761_ = lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_controls_spec__2(v_a_754_, v_out_755_, v_as_756_, v_as_x27_757_, v_b_758_, v_a_759_);
lean_dec(v_as_x27_757_);
lean_dec(v_as_756_);
return v_res_761_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__3(lean_object* v_out_762_, lean_object* v_range_763_, lean_object* v_b_764_, lean_object* v_i_765_, lean_object* v_hs_766_, lean_object* v_hl_767_){
_start:
{
lean_object* v___x_769_; 
v___x_769_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__3___redArg(v_out_762_, v_range_763_, v_b_764_, v_i_765_);
return v___x_769_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__3___boxed(lean_object* v_out_770_, lean_object* v_range_771_, lean_object* v_b_772_, lean_object* v_i_773_, lean_object* v_hs_774_, lean_object* v_hl_775_, lean_object* v___y_776_){
_start:
{
lean_object* v_res_777_; 
v_res_777_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00ArchiveAudit_controls_spec__3(v_out_770_, v_range_771_, v_b_772_, v_i_773_, v_hs_774_, v_hl_775_);
lean_dec_ref(v_range_771_);
return v_res_777_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg___lam__0(lean_object* v_x_781_){
_start:
{
lean_object* v___x_783_; lean_object* v___x_784_; 
v___x_783_ = ((lean_object*)(lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg___lam__0___closed__1));
v___x_784_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_784_, 0, v___x_783_);
return v___x_784_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg___lam__0___boxed(lean_object* v_x_785_, lean_object* v___y_786_){
_start:
{
lean_object* v_res_787_; 
v_res_787_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg___lam__0(v_x_785_);
lean_dec(v_x_785_);
return v_res_787_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapM_loop___at___00main_spec__0(lean_object* v_x_788_, lean_object* v_x_789_){
_start:
{
if (lean_obj_tag(v_x_788_) == 0)
{
lean_object* v___x_790_; lean_object* v___x_791_; 
v___x_790_ = l_List_reverse___redArg(v_x_789_);
v___x_791_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_791_, 0, v___x_790_);
return v___x_791_;
}
else
{
lean_object* v_head_792_; lean_object* v_tail_793_; lean_object* v___x_795_; uint8_t v_isShared_796_; uint8_t v_isSharedCheck_811_; 
v_head_792_ = lean_ctor_get(v_x_788_, 0);
v_tail_793_ = lean_ctor_get(v_x_788_, 1);
v_isSharedCheck_811_ = !lean_is_exclusive(v_x_788_);
if (v_isSharedCheck_811_ == 0)
{
v___x_795_ = v_x_788_;
v_isShared_796_ = v_isSharedCheck_811_;
goto v_resetjp_794_;
}
else
{
lean_inc(v_tail_793_);
lean_inc(v_head_792_);
lean_dec(v_x_788_);
v___x_795_ = lean_box(0);
v_isShared_796_ = v_isSharedCheck_811_;
goto v_resetjp_794_;
}
v_resetjp_794_:
{
lean_object* v___x_797_; lean_object* v___x_798_; lean_object* v___x_799_; lean_object* v___x_800_; lean_object* v___x_801_; lean_object* v___x_802_; lean_object* v___x_803_; lean_object* v___x_804_; 
v___x_797_ = lean_unsigned_to_nat(0u);
v___x_798_ = lean_string_utf8_byte_size(v_head_792_);
v___x_799_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_799_, 0, v_head_792_);
lean_ctor_set(v___x_799_, 1, v___x_797_);
lean_ctor_set(v___x_799_, 2, v___x_798_);
v___x_800_ = l_String_Slice_trimAscii(v___x_799_);
v___x_801_ = l_String_Slice_toString(v___x_800_);
lean_dec_ref(v___x_800_);
v___x_802_ = lean_string_utf8_byte_size(v___x_801_);
v___x_803_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_803_, 0, v___x_801_);
lean_ctor_set(v___x_803_, 1, v___x_797_);
lean_ctor_set(v___x_803_, 2, v___x_802_);
v___x_804_ = l_String_Slice_toNat_x3f(v___x_803_);
lean_dec_ref_known(v___x_803_, 3);
if (lean_obj_tag(v___x_804_) == 0)
{
lean_object* v___x_805_; 
lean_del_object(v___x_795_);
lean_dec(v_tail_793_);
lean_dec(v_x_789_);
v___x_805_ = lean_box(0);
return v___x_805_;
}
else
{
lean_object* v_val_806_; lean_object* v___x_808_; 
v_val_806_ = lean_ctor_get(v___x_804_, 0);
lean_inc(v_val_806_);
lean_dec_ref_known(v___x_804_, 1);
if (v_isShared_796_ == 0)
{
lean_ctor_set(v___x_795_, 1, v_x_789_);
lean_ctor_set(v___x_795_, 0, v_val_806_);
v___x_808_ = v___x_795_;
goto v_reusejp_807_;
}
else
{
lean_object* v_reuseFailAlloc_810_; 
v_reuseFailAlloc_810_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_810_, 0, v_val_806_);
lean_ctor_set(v_reuseFailAlloc_810_, 1, v_x_789_);
v___x_808_ = v_reuseFailAlloc_810_;
goto v_reusejp_807_;
}
v_reusejp_807_:
{
v_x_788_ = v_tail_793_;
v_x_789_ = v___x_808_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg(lean_object* v_val_812_, lean_object* v_val_813_){
_start:
{
lean_object* v___y_816_; lean_object* v_getLine_835_; lean_object* v___x_836_; 
v_getLine_835_ = lean_ctor_get(v_val_812_, 3);
lean_inc_ref(v_getLine_835_);
v___x_836_ = lean_apply_1(v_getLine_835_, lean_box(0));
if (lean_obj_tag(v___x_836_) == 0)
{
lean_object* v_a_837_; lean_object* v___x_839_; uint8_t v_isShared_840_; uint8_t v_isSharedCheck_878_; 
v_a_837_ = lean_ctor_get(v___x_836_, 0);
v_isSharedCheck_878_ = !lean_is_exclusive(v___x_836_);
if (v_isSharedCheck_878_ == 0)
{
v___x_839_ = v___x_836_;
v_isShared_840_ = v_isSharedCheck_878_;
goto v_resetjp_838_;
}
else
{
lean_inc(v_a_837_);
lean_dec(v___x_836_);
v___x_839_ = lean_box(0);
v_isShared_840_ = v_isSharedCheck_878_;
goto v_resetjp_838_;
}
v_resetjp_838_:
{
lean_object* v___x_841_; lean_object* v___x_842_; uint8_t v___x_843_; 
v___x_841_ = lean_string_utf8_byte_size(v_a_837_);
v___x_842_ = lean_unsigned_to_nat(0u);
v___x_843_ = lean_nat_dec_eq(v___x_841_, v___x_842_);
if (v___x_843_ == 0)
{
lean_object* v___x_844_; lean_object* v___x_845_; lean_object* v___x_846_; lean_object* v___x_847_; 
lean_del_object(v___x_839_);
v___x_844_ = ((lean_object*)(lp_agiBlueprint_List_forIn_x27_loop___at___00ArchiveAudit_grid_spec__3___redArg___closed__1));
v___x_845_ = lean_box(0);
v___x_846_ = l_String_splitOnAux(v_a_837_, v___x_844_, v___x_842_, v___x_842_, v___x_842_, v___x_845_);
lean_dec(v_a_837_);
v___x_847_ = lp_agiBlueprint_List_mapM_loop___at___00main_spec__0(v___x_846_, v___x_845_);
if (lean_obj_tag(v___x_847_) == 1)
{
lean_object* v_val_848_; 
v_val_848_ = lean_ctor_get(v___x_847_, 0);
lean_inc(v_val_848_);
if (lean_obj_tag(v_val_848_) == 1)
{
lean_object* v_tail_849_; 
v_tail_849_ = lean_ctor_get(v_val_848_, 1);
lean_inc(v_tail_849_);
if (lean_obj_tag(v_tail_849_) == 1)
{
lean_object* v_tail_850_; 
v_tail_850_ = lean_ctor_get(v_tail_849_, 1);
lean_inc(v_tail_850_);
if (lean_obj_tag(v_tail_850_) == 1)
{
lean_object* v_tail_851_; 
v_tail_851_ = lean_ctor_get(v_tail_850_, 1);
lean_inc(v_tail_851_);
if (lean_obj_tag(v_tail_851_) == 1)
{
lean_object* v_tail_852_; 
v_tail_852_ = lean_ctor_get(v_tail_851_, 1);
lean_inc(v_tail_852_);
if (lean_obj_tag(v_tail_852_) == 1)
{
lean_object* v_tail_853_; 
v_tail_853_ = lean_ctor_get(v_tail_852_, 1);
lean_inc(v_tail_853_);
if (lean_obj_tag(v_tail_853_) == 1)
{
lean_object* v_tail_854_; 
v_tail_854_ = lean_ctor_get(v_tail_853_, 1);
lean_inc(v_tail_854_);
if (lean_obj_tag(v_tail_854_) == 1)
{
lean_object* v_tail_855_; 
v_tail_855_ = lean_ctor_get(v_tail_854_, 1);
if (lean_obj_tag(v_tail_855_) == 0)
{
lean_object* v_head_856_; lean_object* v_head_857_; lean_object* v_head_858_; lean_object* v_head_859_; lean_object* v_head_860_; lean_object* v_head_861_; lean_object* v_head_862_; lean_object* v___x_863_; 
lean_dec_ref_known(v___x_847_, 1);
v_head_856_ = lean_ctor_get(v_val_848_, 0);
lean_inc(v_head_856_);
lean_dec_ref_known(v_val_848_, 2);
v_head_857_ = lean_ctor_get(v_tail_849_, 0);
lean_inc(v_head_857_);
lean_dec_ref_known(v_tail_849_, 2);
v_head_858_ = lean_ctor_get(v_tail_850_, 0);
lean_inc(v_head_858_);
lean_dec_ref_known(v_tail_850_, 2);
v_head_859_ = lean_ctor_get(v_tail_851_, 0);
lean_inc(v_head_859_);
lean_dec_ref_known(v_tail_851_, 2);
v_head_860_ = lean_ctor_get(v_tail_852_, 0);
lean_inc(v_head_860_);
lean_dec_ref_known(v_tail_852_, 2);
v_head_861_ = lean_ctor_get(v_tail_853_, 0);
lean_inc(v_head_861_);
lean_dec_ref_known(v_tail_853_, 2);
v_head_862_ = lean_ctor_get(v_tail_854_, 0);
lean_inc(v_head_862_);
lean_dec_ref_known(v_tail_854_, 2);
lean_inc_ref(v_val_813_);
v___x_863_ = lp_agiBlueprint_ArchiveAudit_grid(v_val_813_, v_head_856_, v_head_857_, v_head_858_, v_head_859_, v_head_860_, v_head_861_, v_head_862_);
lean_dec(v_head_862_);
lean_dec(v_head_860_);
lean_dec(v_head_859_);
lean_dec(v_head_857_);
if (lean_obj_tag(v___x_863_) == 0)
{
lean_dec_ref_known(v___x_863_, 1);
goto _start;
}
else
{
lean_dec_ref(v_val_813_);
lean_dec_ref(v_val_812_);
return v___x_863_;
}
}
else
{
lean_object* v___x_865_; 
lean_dec_ref_known(v_tail_854_, 2);
lean_dec_ref_known(v_tail_853_, 2);
lean_dec_ref_known(v_tail_852_, 2);
lean_dec_ref_known(v_tail_851_, 2);
lean_dec_ref_known(v_tail_850_, 2);
lean_dec_ref_known(v_tail_849_, 2);
lean_dec_ref_known(v_val_848_, 2);
v___x_865_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg___lam__0(v___x_847_);
lean_dec_ref_known(v___x_847_, 1);
v___y_816_ = v___x_865_;
goto v___jp_815_;
}
}
else
{
lean_object* v___x_866_; 
lean_dec(v_tail_854_);
lean_dec_ref_known(v_tail_853_, 2);
lean_dec_ref_known(v_tail_852_, 2);
lean_dec_ref_known(v_tail_851_, 2);
lean_dec_ref_known(v_tail_850_, 2);
lean_dec_ref_known(v_tail_849_, 2);
lean_dec_ref_known(v_val_848_, 2);
v___x_866_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg___lam__0(v___x_847_);
lean_dec_ref_known(v___x_847_, 1);
v___y_816_ = v___x_866_;
goto v___jp_815_;
}
}
else
{
lean_object* v___x_867_; 
lean_dec(v_tail_853_);
lean_dec_ref_known(v_tail_852_, 2);
lean_dec_ref_known(v_tail_851_, 2);
lean_dec_ref_known(v_tail_850_, 2);
lean_dec_ref_known(v_tail_849_, 2);
lean_dec_ref_known(v_val_848_, 2);
v___x_867_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg___lam__0(v___x_847_);
lean_dec_ref_known(v___x_847_, 1);
v___y_816_ = v___x_867_;
goto v___jp_815_;
}
}
else
{
lean_object* v___x_868_; 
lean_dec_ref_known(v_tail_851_, 2);
lean_dec(v_tail_852_);
lean_dec_ref_known(v_tail_850_, 2);
lean_dec_ref_known(v_tail_849_, 2);
lean_dec_ref_known(v_val_848_, 2);
v___x_868_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg___lam__0(v___x_847_);
lean_dec_ref_known(v___x_847_, 1);
v___y_816_ = v___x_868_;
goto v___jp_815_;
}
}
else
{
lean_object* v___x_869_; 
lean_dec(v_tail_851_);
lean_dec_ref_known(v_tail_850_, 2);
lean_dec_ref_known(v_tail_849_, 2);
lean_dec_ref_known(v_val_848_, 2);
v___x_869_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg___lam__0(v___x_847_);
lean_dec_ref_known(v___x_847_, 1);
v___y_816_ = v___x_869_;
goto v___jp_815_;
}
}
else
{
lean_object* v___x_870_; 
lean_dec_ref_known(v_tail_849_, 2);
lean_dec(v_tail_850_);
lean_dec_ref_known(v_val_848_, 2);
v___x_870_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg___lam__0(v___x_847_);
lean_dec_ref_known(v___x_847_, 1);
v___y_816_ = v___x_870_;
goto v___jp_815_;
}
}
else
{
lean_object* v___x_871_; 
lean_dec(v_tail_849_);
lean_dec_ref_known(v_val_848_, 2);
v___x_871_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg___lam__0(v___x_847_);
lean_dec_ref_known(v___x_847_, 1);
v___y_816_ = v___x_871_;
goto v___jp_815_;
}
}
else
{
lean_object* v___x_872_; 
lean_dec(v_val_848_);
v___x_872_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg___lam__0(v___x_847_);
lean_dec_ref_known(v___x_847_, 1);
v___y_816_ = v___x_872_;
goto v___jp_815_;
}
}
else
{
lean_object* v___x_873_; 
v___x_873_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg___lam__0(v___x_847_);
lean_dec(v___x_847_);
v___y_816_ = v___x_873_;
goto v___jp_815_;
}
}
else
{
lean_object* v___x_874_; lean_object* v___x_876_; 
lean_dec(v_a_837_);
lean_dec_ref(v_val_813_);
lean_dec_ref(v_val_812_);
v___x_874_ = lean_box(0);
if (v_isShared_840_ == 0)
{
lean_ctor_set(v___x_839_, 0, v___x_874_);
v___x_876_ = v___x_839_;
goto v_reusejp_875_;
}
else
{
lean_object* v_reuseFailAlloc_877_; 
v_reuseFailAlloc_877_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_877_, 0, v___x_874_);
v___x_876_ = v_reuseFailAlloc_877_;
goto v_reusejp_875_;
}
v_reusejp_875_:
{
return v___x_876_;
}
}
}
}
else
{
lean_object* v_a_879_; lean_object* v___x_881_; uint8_t v_isShared_882_; uint8_t v_isSharedCheck_886_; 
lean_dec_ref(v_val_813_);
lean_dec_ref(v_val_812_);
v_a_879_ = lean_ctor_get(v___x_836_, 0);
v_isSharedCheck_886_ = !lean_is_exclusive(v___x_836_);
if (v_isSharedCheck_886_ == 0)
{
v___x_881_ = v___x_836_;
v_isShared_882_ = v_isSharedCheck_886_;
goto v_resetjp_880_;
}
else
{
lean_inc(v_a_879_);
lean_dec(v___x_836_);
v___x_881_ = lean_box(0);
v_isShared_882_ = v_isSharedCheck_886_;
goto v_resetjp_880_;
}
v_resetjp_880_:
{
lean_object* v___x_884_; 
if (v_isShared_882_ == 0)
{
v___x_884_ = v___x_881_;
goto v_reusejp_883_;
}
else
{
lean_object* v_reuseFailAlloc_885_; 
v_reuseFailAlloc_885_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_885_, 0, v_a_879_);
v___x_884_ = v_reuseFailAlloc_885_;
goto v_reusejp_883_;
}
v_reusejp_883_:
{
return v___x_884_;
}
}
}
v___jp_815_:
{
if (lean_obj_tag(v___y_816_) == 0)
{
lean_object* v_a_817_; lean_object* v___x_819_; uint8_t v_isShared_820_; uint8_t v_isSharedCheck_826_; 
v_a_817_ = lean_ctor_get(v___y_816_, 0);
v_isSharedCheck_826_ = !lean_is_exclusive(v___y_816_);
if (v_isSharedCheck_826_ == 0)
{
v___x_819_ = v___y_816_;
v_isShared_820_ = v_isSharedCheck_826_;
goto v_resetjp_818_;
}
else
{
lean_inc(v_a_817_);
lean_dec(v___y_816_);
v___x_819_ = lean_box(0);
v_isShared_820_ = v_isSharedCheck_826_;
goto v_resetjp_818_;
}
v_resetjp_818_:
{
if (lean_obj_tag(v_a_817_) == 0)
{
lean_object* v_a_821_; lean_object* v___x_823_; 
lean_dec_ref(v_val_813_);
lean_dec_ref(v_val_812_);
v_a_821_ = lean_ctor_get(v_a_817_, 0);
lean_inc(v_a_821_);
lean_dec_ref_known(v_a_817_, 1);
if (v_isShared_820_ == 0)
{
lean_ctor_set(v___x_819_, 0, v_a_821_);
v___x_823_ = v___x_819_;
goto v_reusejp_822_;
}
else
{
lean_object* v_reuseFailAlloc_824_; 
v_reuseFailAlloc_824_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_824_, 0, v_a_821_);
v___x_823_ = v_reuseFailAlloc_824_;
goto v_reusejp_822_;
}
v_reusejp_822_:
{
return v___x_823_;
}
}
else
{
lean_dec_ref_known(v_a_817_, 1);
lean_del_object(v___x_819_);
goto _start;
}
}
}
else
{
lean_object* v_a_827_; lean_object* v___x_829_; uint8_t v_isShared_830_; uint8_t v_isSharedCheck_834_; 
lean_dec_ref(v_val_813_);
lean_dec_ref(v_val_812_);
v_a_827_ = lean_ctor_get(v___y_816_, 0);
v_isSharedCheck_834_ = !lean_is_exclusive(v___y_816_);
if (v_isSharedCheck_834_ == 0)
{
v___x_829_ = v___y_816_;
v_isShared_830_ = v_isSharedCheck_834_;
goto v_resetjp_828_;
}
else
{
lean_inc(v_a_827_);
lean_dec(v___y_816_);
v___x_829_ = lean_box(0);
v_isShared_830_ = v_isSharedCheck_834_;
goto v_resetjp_828_;
}
v_resetjp_828_:
{
lean_object* v___x_832_; 
if (v_isShared_830_ == 0)
{
v___x_832_ = v___x_829_;
goto v_reusejp_831_;
}
else
{
lean_object* v_reuseFailAlloc_833_; 
v_reuseFailAlloc_833_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_833_, 0, v_a_827_);
v___x_832_ = v_reuseFailAlloc_833_;
goto v_reusejp_831_;
}
v_reusejp_831_:
{
return v___x_832_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg___boxed(lean_object* v_val_887_, lean_object* v_val_888_, lean_object* v___y_889_){
_start:
{
lean_object* v_res_890_; 
v_res_890_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg(v_val_887_, v_val_888_);
return v_res_890_;
}
}
LEAN_EXPORT lean_object* _lean_main(lean_object* v_args_898_){
_start:
{
lean_object* v___x_900_; lean_object* v___x_904_; uint8_t v___x_905_; 
v___x_900_ = lean_get_stdout();
v___x_904_ = ((lean_object*)(lp_agiBlueprint_main___closed__3));
v___x_905_ = l_List_beq___at___00Lean_Syntax_instBEqPreresolved_beq_spec__0(v_args_898_, v___x_904_);
if (v___x_905_ == 0)
{
uint8_t v___x_906_; 
v___x_906_ = l_List_isEmpty___redArg(v_args_898_);
lean_dec(v_args_898_);
if (v___x_906_ == 0)
{
lean_dec_ref(v___x_900_);
goto v___jp_901_;
}
else
{
if (v___x_905_ == 0)
{
lean_object* v___x_907_; lean_object* v___x_908_; 
v___x_907_ = lean_get_stdin();
v___x_908_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg(v___x_907_, v___x_900_);
if (lean_obj_tag(v___x_908_) == 0)
{
lean_object* v___x_910_; uint8_t v_isShared_911_; uint8_t v_isSharedCheck_916_; 
v_isSharedCheck_916_ = !lean_is_exclusive(v___x_908_);
if (v_isSharedCheck_916_ == 0)
{
lean_object* v_unused_917_; 
v_unused_917_ = lean_ctor_get(v___x_908_, 0);
lean_dec(v_unused_917_);
v___x_910_ = v___x_908_;
v_isShared_911_ = v_isSharedCheck_916_;
goto v_resetjp_909_;
}
else
{
lean_dec(v___x_908_);
v___x_910_ = lean_box(0);
v_isShared_911_ = v_isSharedCheck_916_;
goto v_resetjp_909_;
}
v_resetjp_909_:
{
lean_object* v___x_912_; lean_object* v___x_914_; 
v___x_912_ = lean_box(0);
if (v_isShared_911_ == 0)
{
lean_ctor_set(v___x_910_, 0, v___x_912_);
v___x_914_ = v___x_910_;
goto v_reusejp_913_;
}
else
{
lean_object* v_reuseFailAlloc_915_; 
v_reuseFailAlloc_915_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_915_, 0, v___x_912_);
v___x_914_ = v_reuseFailAlloc_915_;
goto v_reusejp_913_;
}
v_reusejp_913_:
{
return v___x_914_;
}
}
}
else
{
return v___x_908_;
}
}
else
{
lean_dec_ref(v___x_900_);
goto v___jp_901_;
}
}
}
else
{
lean_object* v___x_918_; 
lean_dec(v_args_898_);
v___x_918_ = lp_agiBlueprint_ArchiveAudit_controls(v___x_900_);
return v___x_918_;
}
v___jp_901_:
{
lean_object* v___x_902_; lean_object* v___x_903_; 
v___x_902_ = ((lean_object*)(lp_agiBlueprint_main___closed__1));
v___x_903_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_903_, 0, v___x_902_);
return v___x_903_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_main___boxed(lean_object* v_args_919_, lean_object* v_a_920_){
_start:
{
lean_object* v_res_921_; 
v_res_921_ = _lean_main(v_args_919_);
return v_res_921_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1(lean_object* v_val_922_, lean_object* v_val_923_, lean_object* v_inst_924_, lean_object* v_a_925_){
_start:
{
lean_object* v___x_927_; 
v___x_927_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___redArg(v_val_922_, v_val_923_);
return v___x_927_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1___boxed(lean_object* v_val_928_, lean_object* v_val_929_, lean_object* v_inst_930_, lean_object* v_a_931_, lean_object* v___y_932_){
_start:
{
lean_object* v_res_933_; 
v_res_933_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__1(v_val_928_, v_val_929_, v_inst_930_, v_a_931_);
return v_res_933_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_F2Upper(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F2AuditMain(uint8_t builtin) {
lean_object * res;
if (_G_initialized) return lean_io_result_mk_ok(lean_box(0));
_G_initialized = true;
lean_initialize_runtime_module();
res = initialize_Init(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Init(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_agiBlueprint_F2Upper(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
char ** lean_setup_args(int argc, char ** argv);
#if defined(WIN32) || defined(_WIN32)
#include <windows.h>
#endif
lean_object* run_main(int argc, char ** argv) {
    lean_object* in = lean_box(0);
    int i = argc;
    while (i > 1) {
      lean_object* n;
      i--;
      n = lean_alloc_ctor(1,2,0); lean_ctor_set(n, 0, lean_mk_string(argv[i])); lean_ctor_set(n, 1, in);
      in = n;
    }
    return _lean_main(in);
}
int main(int argc, char ** argv) {
#if defined(WIN32) || defined(_WIN32)
  SetErrorMode(SEM_FAILCRITICALERRORS);
  SetConsoleOutputCP(CP_UTF8);
#endif
  lean_object* res;
  argv = lean_setup_args(argc, argv);
  res = initialize_agiBlueprint_F2AuditMain(1 /* builtin */);
  lean_io_mark_end_initialization();
  if (lean_io_result_is_ok(res)) {
    lean_dec_ref(res);
    lean_init_task_manager();
    res = lean_run_main(&run_main, argc, argv);
  }
  lean_finalize_task_manager();
  if (lean_io_result_is_ok(res)) {
    int ret = 0;
    lean_dec_ref(res);
    return ret;
  } else {
    lean_io_result_show_error(res);
    lean_dec_ref(res);
    return 1;
  }
}
#ifdef __cplusplus
}
#endif
