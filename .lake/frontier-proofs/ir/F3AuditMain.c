// Lean compiler output
// Module: F3AuditMain
// Imports: public import Init public meta import Init public import F3Warm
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
lean_object* l_List_finRange(lean_object*);
lean_object* lean_nat_pow(lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* l_Nat_reprFast(lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* l_IO_FS_Stream_putStrLn(lean_object*, lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
lean_object* l_String_Slice_trimAscii(lean_object*);
lean_object* l_String_Slice_toString(lean_object*);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
lean_object* lean_array_get_borrowed(lean_object*, lean_object*, lean_object*);
lean_object* l_String_Slice_toNat_x3f(lean_object*);
lean_object* lean_get_stdin();
lean_object* lean_get_stdout();
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
lean_object* l_String_splitOnAux(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_array_push(lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
uint8_t l_Nat_testBit(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_FullFrontier_f3Learner(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_natural___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 37, .m_capacity = 37, .m_length = 36, .m_data = "expected an unsigned decimal integer"};
static const lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_natural___closed__0 = (const lean_object*)&lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_natural___closed__0_value;
static const lean_ctor_object lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_natural___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 18}, .m_objs = {((lean_object*)&lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_natural___closed__0_value)}};
static const lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_natural___closed__1 = (const lean_object*)&lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_natural___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_natural(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_natural___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource___lam__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource___lam__1(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource___lam__1___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 23, .m_capacity = 23, .m_length = 22, .m_data = "expected OLD SIGNATURE"};
static const lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg___closed__0 = (const lean_object*)&lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg___closed__0_value;
static const lean_ctor_object lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 18}, .m_objs = {((lean_object*)&lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg___closed__0_value)}};
static const lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg___closed__1 = (const lean_object*)&lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg___closed__1_value;
static const lean_string_object lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = " "};
static const lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg___closed__2 = (const lean_object*)&lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg___closed__2_value;
static const lean_string_object lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 26, .m_capacity = 26, .m_length = 25, .m_data = "invalid public source row"};
static const lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg___closed__3 = (const lean_object*)&lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg___closed__3_value;
static const lean_ctor_object lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 18}, .m_objs = {((lean_object*)&lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg___closed__3_value)}};
static const lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg___closed__4 = (const lean_object*)&lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg___closed__4_value;
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource___closed__0 = (const lean_object*)&lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource___closed__0_value;
static const lean_ctor_object lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource___closed__1 = (const lean_object*)&lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_emit(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_emit___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00__private_F3AuditMain_0__F3AuditMain_bits_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_bits(lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "COMMIT "};
static const lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__0 = (const lean_object*)&lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__0_value;
static const lean_string_object lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 46, .m_capacity = 46, .m_length = 45, .m_data = "candidate exceeded target intervention budget"};
static const lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__1 = (const lean_object*)&lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__1_value;
static const lean_ctor_object lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 18}, .m_objs = {((lean_object*)&lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__1_value)}};
static const lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__2 = (const lean_object*)&lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__2_value;
static const lean_string_object lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "PROBE "};
static const lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__3 = (const lean_object*)&lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__3_value;
static const lean_string_object lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "0"};
static const lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__4 = (const lean_object*)&lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__4_value;
static const lean_string_object lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "1"};
static const lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__5 = (const lean_object*)&lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__5_value;
static const lean_string_object lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 40, .m_capacity = 40, .m_length = 39, .m_data = "expected one binary intervention result"};
static const lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__6 = (const lean_object*)&lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__6_value;
static const lean_ctor_object lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 18}, .m_objs = {((lean_object*)&lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__6_value)}};
static const lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__7 = (const lean_object*)&lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__7_value;
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_F3AuditMain_run___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 22, .m_capacity = 22, .m_length = 21, .m_data = "expected a k c budget"};
static const lean_object* lp_agiBlueprint_F3AuditMain_run___closed__0 = (const lean_object*)&lp_agiBlueprint_F3AuditMain_run___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_F3AuditMain_run___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 18}, .m_objs = {((lean_object*)&lp_agiBlueprint_F3AuditMain_run___closed__0_value)}};
static const lean_object* lp_agiBlueprint_F3AuditMain_run___closed__1 = (const lean_object*)&lp_agiBlueprint_F3AuditMain_run___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F3AuditMain_run(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F3AuditMain_run___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* _lean_main(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_main___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_natural(lean_object* v_text_4_){
_start:
{
lean_object* v___x_6_; lean_object* v___x_7_; lean_object* v___x_8_; lean_object* v___x_9_; 
v___x_6_ = lean_unsigned_to_nat(0u);
v___x_7_ = lean_string_utf8_byte_size(v_text_4_);
v___x_8_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_8_, 0, v_text_4_);
lean_ctor_set(v___x_8_, 1, v___x_6_);
lean_ctor_set(v___x_8_, 2, v___x_7_);
v___x_9_ = l_String_Slice_toNat_x3f(v___x_8_);
lean_dec_ref_known(v___x_8_, 3);
if (lean_obj_tag(v___x_9_) == 1)
{
lean_object* v_val_10_; lean_object* v___x_12_; uint8_t v_isShared_13_; uint8_t v_isSharedCheck_17_; 
v_val_10_ = lean_ctor_get(v___x_9_, 0);
v_isSharedCheck_17_ = !lean_is_exclusive(v___x_9_);
if (v_isSharedCheck_17_ == 0)
{
v___x_12_ = v___x_9_;
v_isShared_13_ = v_isSharedCheck_17_;
goto v_resetjp_11_;
}
else
{
lean_inc(v_val_10_);
lean_dec(v___x_9_);
v___x_12_ = lean_box(0);
v_isShared_13_ = v_isSharedCheck_17_;
goto v_resetjp_11_;
}
v_resetjp_11_:
{
lean_object* v___x_15_; 
if (v_isShared_13_ == 0)
{
lean_ctor_set_tag(v___x_12_, 0);
v___x_15_ = v___x_12_;
goto v_reusejp_14_;
}
else
{
lean_object* v_reuseFailAlloc_16_; 
v_reuseFailAlloc_16_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_16_, 0, v_val_10_);
v___x_15_ = v_reuseFailAlloc_16_;
goto v_reusejp_14_;
}
v_reusejp_14_:
{
return v___x_15_;
}
}
}
else
{
lean_object* v___x_18_; lean_object* v___x_19_; 
lean_dec(v___x_9_);
v___x_18_ = ((lean_object*)(lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_natural___closed__1));
v___x_19_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_19_, 0, v___x_18_);
return v___x_19_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_natural___boxed(lean_object* v_text_20_, lean_object* v_a_21_){
_start:
{
lean_object* v_res_22_; 
v_res_22_ = lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_natural(v_text_20_);
return v_res_22_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource___lam__0(lean_object* v___x_23_, lean_object* v_a_24_, lean_object* v_x_25_, lean_object* v_j_26_){
_start:
{
lean_object* v___x_27_; lean_object* v_snd_28_; uint8_t v___x_29_; 
v___x_27_ = lean_array_get_borrowed(v___x_23_, v_a_24_, v_x_25_);
v_snd_28_ = lean_ctor_get(v___x_27_, 1);
v___x_29_ = l_Nat_testBit(v_snd_28_, v_j_26_);
return v___x_29_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource___lam__0___boxed(lean_object* v___x_30_, lean_object* v_a_31_, lean_object* v_x_32_, lean_object* v_j_33_){
_start:
{
uint8_t v_res_34_; lean_object* v_r_35_; 
v_res_34_ = lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource___lam__0(v___x_30_, v_a_31_, v_x_32_, v_j_33_);
lean_dec(v_j_33_);
lean_dec(v_x_32_);
lean_dec_ref(v_a_31_);
lean_dec_ref(v___x_30_);
v_r_35_ = lean_box(v_res_34_);
return v_r_35_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource___lam__1(lean_object* v___x_36_, lean_object* v_a_37_, lean_object* v_x_38_){
_start:
{
lean_object* v___x_39_; lean_object* v_fst_40_; 
v___x_39_ = lean_array_get_borrowed(v___x_36_, v_a_37_, v_x_38_);
v_fst_40_ = lean_ctor_get(v___x_39_, 0);
lean_inc(v_fst_40_);
return v_fst_40_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource___lam__1___boxed(lean_object* v___x_41_, lean_object* v_a_42_, lean_object* v_x_43_){
_start:
{
lean_object* v_res_44_; 
v_res_44_ = lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource___lam__1(v___x_41_, v_a_42_, v_x_43_);
lean_dec(v_x_43_);
lean_dec_ref(v_a_42_);
lean_dec_ref(v___x_41_);
return v_res_44_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg(lean_object* v_input_52_, lean_object* v_c_53_, lean_object* v_range_54_, lean_object* v_b_55_, lean_object* v_i_56_){
_start:
{
lean_object* v_stop_58_; lean_object* v_step_59_; uint8_t v___x_60_; 
v_stop_58_ = lean_ctor_get(v_range_54_, 1);
v_step_59_ = lean_ctor_get(v_range_54_, 2);
v___x_60_ = lean_nat_dec_lt(v_i_56_, v_stop_58_);
if (v___x_60_ == 0)
{
lean_object* v___x_61_; 
lean_dec(v_i_56_);
lean_dec_ref(v_input_52_);
v___x_61_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_61_, 0, v_b_55_);
return v___x_61_;
}
else
{
lean_object* v_getLine_62_; lean_object* v___x_63_; 
v_getLine_62_ = lean_ctor_get(v_input_52_, 3);
lean_inc_ref(v_getLine_62_);
v___x_63_ = lean_apply_1(v_getLine_62_, lean_box(0));
if (lean_obj_tag(v___x_63_) == 0)
{
lean_object* v_a_64_; lean_object* v___x_66_; uint8_t v_isShared_67_; uint8_t v_isSharedCheck_133_; 
v_a_64_ = lean_ctor_get(v___x_63_, 0);
v_isSharedCheck_133_ = !lean_is_exclusive(v___x_63_);
if (v_isSharedCheck_133_ == 0)
{
v___x_66_ = v___x_63_;
v_isShared_67_ = v_isSharedCheck_133_;
goto v_resetjp_65_;
}
else
{
lean_inc(v_a_64_);
lean_dec(v___x_63_);
v___x_66_ = lean_box(0);
v_isShared_67_ = v_isSharedCheck_133_;
goto v_resetjp_65_;
}
v_resetjp_65_:
{
lean_object* v___x_73_; lean_object* v___x_74_; lean_object* v___x_75_; lean_object* v___x_76_; lean_object* v___x_77_; lean_object* v___x_78_; lean_object* v___x_79_; lean_object* v___x_80_; 
v___x_73_ = lean_unsigned_to_nat(0u);
v___x_74_ = lean_string_utf8_byte_size(v_a_64_);
v___x_75_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_75_, 0, v_a_64_);
lean_ctor_set(v___x_75_, 1, v___x_73_);
lean_ctor_set(v___x_75_, 2, v___x_74_);
v___x_76_ = l_String_Slice_trimAscii(v___x_75_);
v___x_77_ = l_String_Slice_toString(v___x_76_);
lean_dec_ref(v___x_76_);
v___x_78_ = ((lean_object*)(lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg___closed__2));
v___x_79_ = lean_box(0);
v___x_80_ = l_String_splitOnAux(v___x_77_, v___x_78_, v___x_73_, v___x_73_, v___x_73_, v___x_79_);
lean_dec_ref(v___x_77_);
if (lean_obj_tag(v___x_80_) == 1)
{
lean_object* v_tail_81_; 
v_tail_81_ = lean_ctor_get(v___x_80_, 1);
lean_inc(v_tail_81_);
if (lean_obj_tag(v_tail_81_) == 1)
{
lean_object* v_tail_82_; 
v_tail_82_ = lean_ctor_get(v_tail_81_, 1);
if (lean_obj_tag(v_tail_82_) == 0)
{
lean_object* v_head_83_; lean_object* v_head_84_; lean_object* v___x_86_; uint8_t v_isShared_87_; uint8_t v_isSharedCheck_131_; 
lean_del_object(v___x_66_);
v_head_83_ = lean_ctor_get(v___x_80_, 0);
lean_inc(v_head_83_);
lean_dec_ref_known(v___x_80_, 2);
v_head_84_ = lean_ctor_get(v_tail_81_, 0);
v_isSharedCheck_131_ = !lean_is_exclusive(v_tail_81_);
if (v_isSharedCheck_131_ == 0)
{
lean_object* v_unused_132_; 
v_unused_132_ = lean_ctor_get(v_tail_81_, 1);
lean_dec(v_unused_132_);
v___x_86_ = v_tail_81_;
v_isShared_87_ = v_isSharedCheck_131_;
goto v_resetjp_85_;
}
else
{
lean_inc(v_head_84_);
lean_dec(v_tail_81_);
v___x_86_ = lean_box(0);
v_isShared_87_ = v_isSharedCheck_131_;
goto v_resetjp_85_;
}
v_resetjp_85_:
{
lean_object* v___x_88_; 
v___x_88_ = lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_natural(v_head_83_);
if (lean_obj_tag(v___x_88_) == 0)
{
lean_object* v_a_89_; lean_object* v___x_90_; 
v_a_89_ = lean_ctor_get(v___x_88_, 0);
lean_inc(v_a_89_);
lean_dec_ref_known(v___x_88_, 1);
v___x_90_ = lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_natural(v_head_84_);
if (lean_obj_tag(v___x_90_) == 0)
{
lean_object* v_a_91_; lean_object* v___x_93_; uint8_t v_isShared_94_; uint8_t v_isSharedCheck_114_; 
v_a_91_ = lean_ctor_get(v___x_90_, 0);
v_isSharedCheck_114_ = !lean_is_exclusive(v___x_90_);
if (v_isSharedCheck_114_ == 0)
{
v___x_93_ = v___x_90_;
v_isShared_94_ = v_isSharedCheck_114_;
goto v_resetjp_92_;
}
else
{
lean_inc(v_a_91_);
lean_dec(v___x_90_);
v___x_93_ = lean_box(0);
v_isShared_94_ = v_isSharedCheck_114_;
goto v_resetjp_92_;
}
v_resetjp_92_:
{
lean_object* v___x_95_; uint8_t v___y_97_; uint8_t v___x_110_; 
v___x_95_ = lean_unsigned_to_nat(1u);
v___x_110_ = lean_nat_dec_le(v_a_89_, v___x_95_);
if (v___x_110_ == 0)
{
v___y_97_ = v___x_110_;
goto v___jp_96_;
}
else
{
lean_object* v___x_111_; lean_object* v___x_112_; uint8_t v___x_113_; 
v___x_111_ = lean_unsigned_to_nat(2u);
v___x_112_ = lean_nat_pow(v___x_111_, v_c_53_);
v___x_113_ = lean_nat_dec_lt(v_a_91_, v___x_112_);
lean_dec(v___x_112_);
v___y_97_ = v___x_113_;
goto v___jp_96_;
}
v___jp_96_:
{
if (v___y_97_ == 0)
{
lean_object* v___x_98_; lean_object* v___x_100_; 
lean_dec(v_a_91_);
lean_dec(v_a_89_);
lean_del_object(v___x_86_);
lean_dec(v_i_56_);
lean_dec_ref(v_b_55_);
lean_dec_ref(v_input_52_);
v___x_98_ = ((lean_object*)(lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg___closed__4));
if (v_isShared_94_ == 0)
{
lean_ctor_set_tag(v___x_93_, 1);
lean_ctor_set(v___x_93_, 0, v___x_98_);
v___x_100_ = v___x_93_;
goto v_reusejp_99_;
}
else
{
lean_object* v_reuseFailAlloc_101_; 
v_reuseFailAlloc_101_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_101_, 0, v___x_98_);
v___x_100_ = v_reuseFailAlloc_101_;
goto v_reusejp_99_;
}
v_reusejp_99_:
{
return v___x_100_;
}
}
else
{
uint8_t v___x_102_; lean_object* v___x_103_; lean_object* v___x_105_; 
lean_del_object(v___x_93_);
v___x_102_ = lean_nat_dec_eq(v_a_89_, v___x_95_);
lean_dec(v_a_89_);
v___x_103_ = lean_box(v___x_102_);
if (v_isShared_87_ == 0)
{
lean_ctor_set_tag(v___x_86_, 0);
lean_ctor_set(v___x_86_, 1, v_a_91_);
lean_ctor_set(v___x_86_, 0, v___x_103_);
v___x_105_ = v___x_86_;
goto v_reusejp_104_;
}
else
{
lean_object* v_reuseFailAlloc_109_; 
v_reuseFailAlloc_109_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_109_, 0, v___x_103_);
lean_ctor_set(v_reuseFailAlloc_109_, 1, v_a_91_);
v___x_105_ = v_reuseFailAlloc_109_;
goto v_reusejp_104_;
}
v_reusejp_104_:
{
lean_object* v___x_106_; lean_object* v___x_107_; 
v___x_106_ = lean_array_push(v_b_55_, v___x_105_);
v___x_107_ = lean_nat_add(v_i_56_, v_step_59_);
lean_dec(v_i_56_);
v_b_55_ = v___x_106_;
v_i_56_ = v___x_107_;
goto _start;
}
}
}
}
}
else
{
lean_object* v_a_115_; lean_object* v___x_117_; uint8_t v_isShared_118_; uint8_t v_isSharedCheck_122_; 
lean_dec(v_a_89_);
lean_del_object(v___x_86_);
lean_dec(v_i_56_);
lean_dec_ref(v_b_55_);
lean_dec_ref(v_input_52_);
v_a_115_ = lean_ctor_get(v___x_90_, 0);
v_isSharedCheck_122_ = !lean_is_exclusive(v___x_90_);
if (v_isSharedCheck_122_ == 0)
{
v___x_117_ = v___x_90_;
v_isShared_118_ = v_isSharedCheck_122_;
goto v_resetjp_116_;
}
else
{
lean_inc(v_a_115_);
lean_dec(v___x_90_);
v___x_117_ = lean_box(0);
v_isShared_118_ = v_isSharedCheck_122_;
goto v_resetjp_116_;
}
v_resetjp_116_:
{
lean_object* v___x_120_; 
if (v_isShared_118_ == 0)
{
v___x_120_ = v___x_117_;
goto v_reusejp_119_;
}
else
{
lean_object* v_reuseFailAlloc_121_; 
v_reuseFailAlloc_121_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_121_, 0, v_a_115_);
v___x_120_ = v_reuseFailAlloc_121_;
goto v_reusejp_119_;
}
v_reusejp_119_:
{
return v___x_120_;
}
}
}
}
else
{
lean_object* v_a_123_; lean_object* v___x_125_; uint8_t v_isShared_126_; uint8_t v_isSharedCheck_130_; 
lean_del_object(v___x_86_);
lean_dec(v_head_84_);
lean_dec(v_i_56_);
lean_dec_ref(v_b_55_);
lean_dec_ref(v_input_52_);
v_a_123_ = lean_ctor_get(v___x_88_, 0);
v_isSharedCheck_130_ = !lean_is_exclusive(v___x_88_);
if (v_isSharedCheck_130_ == 0)
{
v___x_125_ = v___x_88_;
v_isShared_126_ = v_isSharedCheck_130_;
goto v_resetjp_124_;
}
else
{
lean_inc(v_a_123_);
lean_dec(v___x_88_);
v___x_125_ = lean_box(0);
v_isShared_126_ = v_isSharedCheck_130_;
goto v_resetjp_124_;
}
v_resetjp_124_:
{
lean_object* v___x_128_; 
if (v_isShared_126_ == 0)
{
v___x_128_ = v___x_125_;
goto v_reusejp_127_;
}
else
{
lean_object* v_reuseFailAlloc_129_; 
v_reuseFailAlloc_129_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_129_, 0, v_a_123_);
v___x_128_ = v_reuseFailAlloc_129_;
goto v_reusejp_127_;
}
v_reusejp_127_:
{
return v___x_128_;
}
}
}
}
}
else
{
lean_dec_ref_known(v_tail_81_, 2);
lean_dec_ref_known(v___x_80_, 2);
lean_dec(v_i_56_);
lean_dec_ref(v_b_55_);
lean_dec_ref(v_input_52_);
goto v___jp_68_;
}
}
else
{
lean_dec(v_tail_81_);
lean_dec_ref_known(v___x_80_, 2);
lean_dec(v_i_56_);
lean_dec_ref(v_b_55_);
lean_dec_ref(v_input_52_);
goto v___jp_68_;
}
}
else
{
lean_dec(v___x_80_);
lean_dec(v_i_56_);
lean_dec_ref(v_b_55_);
lean_dec_ref(v_input_52_);
goto v___jp_68_;
}
v___jp_68_:
{
lean_object* v___x_69_; lean_object* v___x_71_; 
v___x_69_ = ((lean_object*)(lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg___closed__1));
if (v_isShared_67_ == 0)
{
lean_ctor_set_tag(v___x_66_, 1);
lean_ctor_set(v___x_66_, 0, v___x_69_);
v___x_71_ = v___x_66_;
goto v_reusejp_70_;
}
else
{
lean_object* v_reuseFailAlloc_72_; 
v_reuseFailAlloc_72_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_72_, 0, v___x_69_);
v___x_71_ = v_reuseFailAlloc_72_;
goto v_reusejp_70_;
}
v_reusejp_70_:
{
return v___x_71_;
}
}
}
}
else
{
lean_object* v_a_134_; lean_object* v___x_136_; uint8_t v_isShared_137_; uint8_t v_isSharedCheck_141_; 
lean_dec(v_i_56_);
lean_dec_ref(v_b_55_);
lean_dec_ref(v_input_52_);
v_a_134_ = lean_ctor_get(v___x_63_, 0);
v_isSharedCheck_141_ = !lean_is_exclusive(v___x_63_);
if (v_isSharedCheck_141_ == 0)
{
v___x_136_ = v___x_63_;
v_isShared_137_ = v_isSharedCheck_141_;
goto v_resetjp_135_;
}
else
{
lean_inc(v_a_134_);
lean_dec(v___x_63_);
v___x_136_ = lean_box(0);
v_isShared_137_ = v_isSharedCheck_141_;
goto v_resetjp_135_;
}
v_resetjp_135_:
{
lean_object* v___x_139_; 
if (v_isShared_137_ == 0)
{
v___x_139_ = v___x_136_;
goto v_reusejp_138_;
}
else
{
lean_object* v_reuseFailAlloc_140_; 
v_reuseFailAlloc_140_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_140_, 0, v_a_134_);
v___x_139_ = v_reuseFailAlloc_140_;
goto v_reusejp_138_;
}
v_reusejp_138_:
{
return v___x_139_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg___boxed(lean_object* v_input_142_, lean_object* v_c_143_, lean_object* v_range_144_, lean_object* v_b_145_, lean_object* v_i_146_, lean_object* v___y_147_){
_start:
{
lean_object* v_res_148_; 
v_res_148_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg(v_input_142_, v_c_143_, v_range_144_, v_b_145_, v_i_146_);
lean_dec_ref(v_range_144_);
lean_dec(v_c_143_);
return v_res_148_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource(lean_object* v_a_155_, lean_object* v_c_156_, lean_object* v_input_157_){
_start:
{
lean_object* v___x_159_; lean_object* v_rows_160_; lean_object* v___x_161_; lean_object* v___x_162_; lean_object* v___x_163_; 
v___x_159_ = lean_unsigned_to_nat(0u);
v_rows_160_ = ((lean_object*)(lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource___closed__0));
v___x_161_ = lean_unsigned_to_nat(1u);
v___x_162_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_162_, 0, v___x_159_);
lean_ctor_set(v___x_162_, 1, v_a_155_);
lean_ctor_set(v___x_162_, 2, v___x_161_);
v___x_163_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg(v_input_157_, v_c_156_, v___x_162_, v_rows_160_, v___x_159_);
lean_dec_ref_known(v___x_162_, 3);
if (lean_obj_tag(v___x_163_) == 0)
{
lean_object* v_a_164_; lean_object* v___x_166_; uint8_t v_isShared_167_; uint8_t v_isSharedCheck_175_; 
v_a_164_ = lean_ctor_get(v___x_163_, 0);
v_isSharedCheck_175_ = !lean_is_exclusive(v___x_163_);
if (v_isSharedCheck_175_ == 0)
{
v___x_166_ = v___x_163_;
v_isShared_167_ = v_isSharedCheck_175_;
goto v_resetjp_165_;
}
else
{
lean_inc(v_a_164_);
lean_dec(v___x_163_);
v___x_166_ = lean_box(0);
v_isShared_167_ = v_isSharedCheck_175_;
goto v_resetjp_165_;
}
v_resetjp_165_:
{
lean_object* v___x_168_; lean_object* v___f_169_; lean_object* v___f_170_; lean_object* v___x_171_; lean_object* v___x_173_; 
v___x_168_ = ((lean_object*)(lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource___closed__1));
lean_inc(v_a_164_);
v___f_169_ = lean_alloc_closure((void*)(lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource___lam__0___boxed), 4, 2);
lean_closure_set(v___f_169_, 0, v___x_168_);
lean_closure_set(v___f_169_, 1, v_a_164_);
v___f_170_ = lean_alloc_closure((void*)(lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource___lam__1___boxed), 3, 2);
lean_closure_set(v___f_170_, 0, v___x_168_);
lean_closure_set(v___f_170_, 1, v_a_164_);
v___x_171_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_171_, 0, v___f_169_);
lean_ctor_set(v___x_171_, 1, v___f_170_);
if (v_isShared_167_ == 0)
{
lean_ctor_set(v___x_166_, 0, v___x_171_);
v___x_173_ = v___x_166_;
goto v_reusejp_172_;
}
else
{
lean_object* v_reuseFailAlloc_174_; 
v_reuseFailAlloc_174_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_174_, 0, v___x_171_);
v___x_173_ = v_reuseFailAlloc_174_;
goto v_reusejp_172_;
}
v_reusejp_172_:
{
return v___x_173_;
}
}
}
else
{
lean_object* v_a_176_; lean_object* v___x_178_; uint8_t v_isShared_179_; uint8_t v_isSharedCheck_183_; 
v_a_176_ = lean_ctor_get(v___x_163_, 0);
v_isSharedCheck_183_ = !lean_is_exclusive(v___x_163_);
if (v_isSharedCheck_183_ == 0)
{
v___x_178_ = v___x_163_;
v_isShared_179_ = v_isSharedCheck_183_;
goto v_resetjp_177_;
}
else
{
lean_inc(v_a_176_);
lean_dec(v___x_163_);
v___x_178_ = lean_box(0);
v_isShared_179_ = v_isSharedCheck_183_;
goto v_resetjp_177_;
}
v_resetjp_177_:
{
lean_object* v___x_181_; 
if (v_isShared_179_ == 0)
{
v___x_181_ = v___x_178_;
goto v_reusejp_180_;
}
else
{
lean_object* v_reuseFailAlloc_182_; 
v_reuseFailAlloc_182_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_182_, 0, v_a_176_);
v___x_181_ = v_reuseFailAlloc_182_;
goto v_reusejp_180_;
}
v_reusejp_180_:
{
return v___x_181_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource___boxed(lean_object* v_a_184_, lean_object* v_c_185_, lean_object* v_input_186_, lean_object* v_a_187_){
_start:
{
lean_object* v_res_188_; 
v_res_188_ = lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource(v_a_184_, v_c_185_, v_input_186_);
lean_dec(v_c_185_);
return v_res_188_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0(lean_object* v_input_189_, lean_object* v_c_190_, lean_object* v_range_191_, lean_object* v_b_192_, lean_object* v_i_193_, lean_object* v_hs_194_, lean_object* v_hl_195_){
_start:
{
lean_object* v___x_197_; 
v___x_197_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___redArg(v_input_189_, v_c_190_, v_range_191_, v_b_192_, v_i_193_);
return v___x_197_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0___boxed(lean_object* v_input_198_, lean_object* v_c_199_, lean_object* v_range_200_, lean_object* v_b_201_, lean_object* v_i_202_, lean_object* v_hs_203_, lean_object* v_hl_204_, lean_object* v___y_205_){
_start:
{
lean_object* v_res_206_; 
v_res_206_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F3AuditMain_0__F3AuditMain_readSource_spec__0(v_input_198_, v_c_199_, v_range_200_, v_b_201_, v_i_202_, v_hs_203_, v_hl_204_);
lean_dec_ref(v_range_200_);
lean_dec(v_c_199_);
return v_res_206_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_emit(lean_object* v_output_207_, lean_object* v_line_208_){
_start:
{
lean_object* v___x_210_; 
lean_inc_ref(v_output_207_);
v___x_210_ = l_IO_FS_Stream_putStrLn(v_output_207_, v_line_208_);
if (lean_obj_tag(v___x_210_) == 0)
{
lean_object* v_flush_211_; lean_object* v___x_212_; 
lean_dec_ref_known(v___x_210_, 1);
v_flush_211_ = lean_ctor_get(v_output_207_, 0);
lean_inc_ref(v_flush_211_);
lean_dec_ref(v_output_207_);
v___x_212_ = lean_apply_1(v_flush_211_, lean_box(0));
return v___x_212_;
}
else
{
lean_dec_ref(v_output_207_);
return v___x_210_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_emit___boxed(lean_object* v_output_213_, lean_object* v_line_214_, lean_object* v_a_215_){
_start:
{
lean_object* v_res_216_; 
v_res_216_ = lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_emit(v_output_213_, v_line_214_);
return v_res_216_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00__private_F3AuditMain_0__F3AuditMain_bits_spec__0(lean_object* v_word_217_, lean_object* v_x_218_, lean_object* v_x_219_){
_start:
{
if (lean_obj_tag(v_x_219_) == 0)
{
lean_dec_ref(v_word_217_);
return v_x_218_;
}
else
{
lean_object* v_head_220_; lean_object* v_tail_221_; lean_object* v___x_222_; uint8_t v___x_223_; 
v_head_220_ = lean_ctor_get(v_x_219_, 0);
lean_inc_n(v_head_220_, 2);
v_tail_221_ = lean_ctor_get(v_x_219_, 1);
lean_inc(v_tail_221_);
lean_dec_ref_known(v_x_219_, 2);
lean_inc_ref(v_word_217_);
v___x_222_ = lean_apply_1(v_word_217_, v_head_220_);
v___x_223_ = lean_unbox(v___x_222_);
if (v___x_223_ == 0)
{
lean_dec(v_head_220_);
v_x_219_ = v_tail_221_;
goto _start;
}
else
{
lean_object* v___x_225_; lean_object* v___x_226_; lean_object* v___x_227_; 
v___x_225_ = lean_unsigned_to_nat(2u);
v___x_226_ = lean_nat_pow(v___x_225_, v_head_220_);
lean_dec(v_head_220_);
v___x_227_ = lean_nat_add(v_x_218_, v___x_226_);
lean_dec(v___x_226_);
lean_dec(v_x_218_);
v_x_218_ = v___x_227_;
v_x_219_ = v_tail_221_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_bits(lean_object* v_a_229_, lean_object* v_word_230_){
_start:
{
lean_object* v___x_231_; lean_object* v___x_232_; lean_object* v___x_233_; 
v___x_231_ = lean_unsigned_to_nat(0u);
v___x_232_ = l_List_finRange(v_a_229_);
v___x_233_ = lp_agiBlueprint_List_foldl___at___00__private_F3AuditMain_0__F3AuditMain_bits_spec__0(v_word_230_, v___x_231_, v___x_232_);
return v___x_233_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve(lean_object* v_a_244_, lean_object* v_input_245_, lean_object* v_output_246_, lean_object* v_x_247_, lean_object* v_x_248_){
_start:
{
if (lean_obj_tag(v_x_248_) == 0)
{
lean_object* v_a_250_; lean_object* v___x_251_; lean_object* v___x_252_; lean_object* v___x_253_; lean_object* v___x_254_; lean_object* v___x_255_; lean_object* v___x_256_; lean_object* v___x_257_; 
lean_dec(v_x_247_);
lean_dec_ref(v_input_245_);
v_a_250_ = lean_ctor_get(v_x_248_, 0);
lean_inc(v_a_250_);
lean_dec_ref_known(v_x_248_, 1);
v___x_251_ = ((lean_object*)(lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__0));
v___x_252_ = lean_box(0);
v___x_253_ = lean_apply_1(v_a_250_, v___x_252_);
v___x_254_ = lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_bits(v_a_244_, v___x_253_);
v___x_255_ = l_Nat_reprFast(v___x_254_);
v___x_256_ = lean_string_append(v___x_251_, v___x_255_);
lean_dec_ref(v___x_255_);
v___x_257_ = lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_emit(v_output_246_, v___x_256_);
return v___x_257_;
}
else
{
lean_object* v_a_258_; lean_object* v_a_259_; lean_object* v_zero_260_; uint8_t v_isZero_261_; 
v_a_258_ = lean_ctor_get(v_x_248_, 0);
lean_inc(v_a_258_);
v_a_259_ = lean_ctor_get(v_x_248_, 1);
lean_inc_ref(v_a_259_);
lean_dec_ref_known(v_x_248_, 2);
v_zero_260_ = lean_unsigned_to_nat(0u);
v_isZero_261_ = lean_nat_dec_eq(v_x_247_, v_zero_260_);
if (v_isZero_261_ == 1)
{
lean_object* v___x_262_; lean_object* v___x_263_; 
lean_dec_ref(v_a_259_);
lean_dec(v_a_258_);
lean_dec(v_x_247_);
lean_dec_ref(v_output_246_);
lean_dec_ref(v_input_245_);
lean_dec(v_a_244_);
v___x_262_ = ((lean_object*)(lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__2));
v___x_263_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_263_, 0, v___x_262_);
return v___x_263_;
}
else
{
lean_object* v___x_264_; lean_object* v___x_265_; lean_object* v___x_266_; lean_object* v___x_267_; lean_object* v___x_268_; 
v___x_264_ = ((lean_object*)(lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__3));
lean_inc(v_a_244_);
v___x_265_ = lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_bits(v_a_244_, v_a_258_);
v___x_266_ = l_Nat_reprFast(v___x_265_);
v___x_267_ = lean_string_append(v___x_264_, v___x_266_);
lean_dec_ref(v___x_266_);
lean_inc_ref(v_output_246_);
v___x_268_ = lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_emit(v_output_246_, v___x_267_);
if (lean_obj_tag(v___x_268_) == 0)
{
lean_object* v_getLine_269_; lean_object* v___x_270_; 
lean_dec_ref_known(v___x_268_, 1);
v_getLine_269_ = lean_ctor_get(v_input_245_, 3);
lean_inc_ref(v_getLine_269_);
v___x_270_ = lean_apply_1(v_getLine_269_, lean_box(0));
if (lean_obj_tag(v___x_270_) == 0)
{
lean_object* v_a_271_; lean_object* v___x_273_; uint8_t v_isShared_274_; uint8_t v_isSharedCheck_295_; 
v_a_271_ = lean_ctor_get(v___x_270_, 0);
v_isSharedCheck_295_ = !lean_is_exclusive(v___x_270_);
if (v_isSharedCheck_295_ == 0)
{
v___x_273_ = v___x_270_;
v_isShared_274_ = v_isSharedCheck_295_;
goto v_resetjp_272_;
}
else
{
lean_inc(v_a_271_);
lean_dec(v___x_270_);
v___x_273_ = lean_box(0);
v_isShared_274_ = v_isSharedCheck_295_;
goto v_resetjp_272_;
}
v_resetjp_272_:
{
lean_object* v_one_275_; lean_object* v_n_276_; lean_object* v___x_277_; lean_object* v___x_278_; lean_object* v___x_279_; lean_object* v___x_280_; lean_object* v___x_281_; uint8_t v___x_282_; 
v_one_275_ = lean_unsigned_to_nat(1u);
v_n_276_ = lean_nat_sub(v_x_247_, v_one_275_);
lean_dec(v_x_247_);
v___x_277_ = lean_string_utf8_byte_size(v_a_271_);
v___x_278_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_278_, 0, v_a_271_);
lean_ctor_set(v___x_278_, 1, v_zero_260_);
lean_ctor_set(v___x_278_, 2, v___x_277_);
v___x_279_ = l_String_Slice_trimAscii(v___x_278_);
v___x_280_ = l_String_Slice_toString(v___x_279_);
lean_dec_ref(v___x_279_);
v___x_281_ = ((lean_object*)(lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__4));
v___x_282_ = lean_string_dec_eq(v___x_280_, v___x_281_);
if (v___x_282_ == 0)
{
lean_object* v___x_283_; uint8_t v___x_284_; 
v___x_283_ = ((lean_object*)(lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__5));
v___x_284_ = lean_string_dec_eq(v___x_280_, v___x_283_);
lean_dec_ref(v___x_280_);
if (v___x_284_ == 0)
{
lean_object* v___x_285_; lean_object* v___x_287_; 
lean_dec(v_n_276_);
lean_dec_ref(v_a_259_);
lean_dec_ref(v_output_246_);
lean_dec_ref(v_input_245_);
lean_dec(v_a_244_);
v___x_285_ = ((lean_object*)(lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___closed__7));
if (v_isShared_274_ == 0)
{
lean_ctor_set_tag(v___x_273_, 1);
lean_ctor_set(v___x_273_, 0, v___x_285_);
v___x_287_ = v___x_273_;
goto v_reusejp_286_;
}
else
{
lean_object* v_reuseFailAlloc_288_; 
v_reuseFailAlloc_288_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_288_, 0, v___x_285_);
v___x_287_ = v_reuseFailAlloc_288_;
goto v_reusejp_286_;
}
v_reusejp_286_:
{
return v___x_287_;
}
}
else
{
lean_object* v___x_289_; lean_object* v___x_290_; 
lean_del_object(v___x_273_);
v___x_289_ = lean_box(v___x_284_);
v___x_290_ = lean_apply_1(v_a_259_, v___x_289_);
v_x_247_ = v_n_276_;
v_x_248_ = v___x_290_;
goto _start;
}
}
else
{
lean_object* v___x_292_; lean_object* v___x_293_; 
lean_dec_ref(v___x_280_);
lean_del_object(v___x_273_);
v___x_292_ = lean_box(v_isZero_261_);
v___x_293_ = lean_apply_1(v_a_259_, v___x_292_);
v_x_247_ = v_n_276_;
v_x_248_ = v___x_293_;
goto _start;
}
}
}
else
{
lean_object* v_a_296_; lean_object* v___x_298_; uint8_t v_isShared_299_; uint8_t v_isSharedCheck_303_; 
lean_dec_ref(v_a_259_);
lean_dec(v_x_247_);
lean_dec_ref(v_output_246_);
lean_dec_ref(v_input_245_);
lean_dec(v_a_244_);
v_a_296_ = lean_ctor_get(v___x_270_, 0);
v_isSharedCheck_303_ = !lean_is_exclusive(v___x_270_);
if (v_isSharedCheck_303_ == 0)
{
v___x_298_ = v___x_270_;
v_isShared_299_ = v_isSharedCheck_303_;
goto v_resetjp_297_;
}
else
{
lean_inc(v_a_296_);
lean_dec(v___x_270_);
v___x_298_ = lean_box(0);
v_isShared_299_ = v_isSharedCheck_303_;
goto v_resetjp_297_;
}
v_resetjp_297_:
{
lean_object* v___x_301_; 
if (v_isShared_299_ == 0)
{
v___x_301_ = v___x_298_;
goto v_reusejp_300_;
}
else
{
lean_object* v_reuseFailAlloc_302_; 
v_reuseFailAlloc_302_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_302_, 0, v_a_296_);
v___x_301_ = v_reuseFailAlloc_302_;
goto v_reusejp_300_;
}
v_reusejp_300_:
{
return v___x_301_;
}
}
}
}
else
{
lean_dec_ref(v_a_259_);
lean_dec(v_x_247_);
lean_dec_ref(v_output_246_);
lean_dec_ref(v_input_245_);
lean_dec(v_a_244_);
return v___x_268_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve___boxed(lean_object* v_a_304_, lean_object* v_input_305_, lean_object* v_output_306_, lean_object* v_x_307_, lean_object* v_x_308_, lean_object* v_a_309_){
_start:
{
lean_object* v_res_310_; 
v_res_310_ = lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve(v_a_304_, v_input_305_, v_output_306_, v_x_307_, v_x_308_);
return v_res_310_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F3AuditMain_run(lean_object* v_args_314_){
_start:
{
if (lean_obj_tag(v_args_314_) == 1)
{
lean_object* v_tail_319_; 
v_tail_319_ = lean_ctor_get(v_args_314_, 1);
lean_inc(v_tail_319_);
if (lean_obj_tag(v_tail_319_) == 1)
{
lean_object* v_tail_320_; 
v_tail_320_ = lean_ctor_get(v_tail_319_, 1);
lean_inc(v_tail_320_);
if (lean_obj_tag(v_tail_320_) == 1)
{
lean_object* v_tail_321_; 
v_tail_321_ = lean_ctor_get(v_tail_320_, 1);
lean_inc(v_tail_321_);
if (lean_obj_tag(v_tail_321_) == 1)
{
lean_object* v_tail_322_; 
v_tail_322_ = lean_ctor_get(v_tail_321_, 1);
if (lean_obj_tag(v_tail_322_) == 0)
{
lean_object* v_head_323_; lean_object* v_head_324_; lean_object* v_head_325_; lean_object* v_head_326_; lean_object* v___x_327_; 
v_head_323_ = lean_ctor_get(v_args_314_, 0);
lean_inc(v_head_323_);
lean_dec_ref_known(v_args_314_, 2);
v_head_324_ = lean_ctor_get(v_tail_319_, 0);
lean_inc(v_head_324_);
lean_dec_ref_known(v_tail_319_, 2);
v_head_325_ = lean_ctor_get(v_tail_320_, 0);
lean_inc(v_head_325_);
lean_dec_ref_known(v_tail_320_, 2);
v_head_326_ = lean_ctor_get(v_tail_321_, 0);
lean_inc(v_head_326_);
lean_dec_ref_known(v_tail_321_, 2);
v___x_327_ = lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_natural(v_head_323_);
if (lean_obj_tag(v___x_327_) == 0)
{
lean_object* v_a_328_; lean_object* v___x_329_; 
v_a_328_ = lean_ctor_get(v___x_327_, 0);
lean_inc(v_a_328_);
lean_dec_ref_known(v___x_327_, 1);
v___x_329_ = lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_natural(v_head_324_);
if (lean_obj_tag(v___x_329_) == 0)
{
lean_object* v___x_330_; 
lean_dec_ref_known(v___x_329_, 1);
v___x_330_ = lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_natural(v_head_325_);
if (lean_obj_tag(v___x_330_) == 0)
{
lean_object* v_a_331_; lean_object* v___x_332_; 
v_a_331_ = lean_ctor_get(v___x_330_, 0);
lean_inc(v_a_331_);
lean_dec_ref_known(v___x_330_, 1);
v___x_332_ = lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_natural(v_head_326_);
if (lean_obj_tag(v___x_332_) == 0)
{
lean_object* v_a_333_; lean_object* v___x_334_; lean_object* v___x_335_; lean_object* v___x_336_; 
v_a_333_ = lean_ctor_get(v___x_332_, 0);
lean_inc(v_a_333_);
lean_dec_ref_known(v___x_332_, 1);
v___x_334_ = lean_get_stdin();
v___x_335_ = lean_get_stdout();
lean_inc_ref(v___x_334_);
lean_inc(v_a_328_);
v___x_336_ = lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_readSource(v_a_328_, v_a_331_, v___x_334_);
if (lean_obj_tag(v___x_336_) == 0)
{
lean_object* v_a_337_; lean_object* v___x_338_; lean_object* v___x_339_; 
v_a_337_ = lean_ctor_get(v___x_336_, 0);
lean_inc(v_a_337_);
lean_dec_ref_known(v___x_336_, 1);
lean_inc(v_a_333_);
lean_inc(v_a_328_);
v___x_338_ = lp_agiBlueprint_FullFrontier_f3Learner(v_a_328_, v_a_331_, v_a_333_, v_a_337_);
v___x_339_ = lp_agiBlueprint___private_F3AuditMain_0__F3AuditMain_serve(v_a_328_, v___x_334_, v___x_335_, v_a_333_, v___x_338_);
return v___x_339_;
}
else
{
lean_object* v_a_340_; lean_object* v___x_342_; uint8_t v_isShared_343_; uint8_t v_isSharedCheck_347_; 
lean_dec_ref(v___x_335_);
lean_dec_ref(v___x_334_);
lean_dec(v_a_333_);
lean_dec(v_a_331_);
lean_dec(v_a_328_);
v_a_340_ = lean_ctor_get(v___x_336_, 0);
v_isSharedCheck_347_ = !lean_is_exclusive(v___x_336_);
if (v_isSharedCheck_347_ == 0)
{
v___x_342_ = v___x_336_;
v_isShared_343_ = v_isSharedCheck_347_;
goto v_resetjp_341_;
}
else
{
lean_inc(v_a_340_);
lean_dec(v___x_336_);
v___x_342_ = lean_box(0);
v_isShared_343_ = v_isSharedCheck_347_;
goto v_resetjp_341_;
}
v_resetjp_341_:
{
lean_object* v___x_345_; 
if (v_isShared_343_ == 0)
{
v___x_345_ = v___x_342_;
goto v_reusejp_344_;
}
else
{
lean_object* v_reuseFailAlloc_346_; 
v_reuseFailAlloc_346_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_346_, 0, v_a_340_);
v___x_345_ = v_reuseFailAlloc_346_;
goto v_reusejp_344_;
}
v_reusejp_344_:
{
return v___x_345_;
}
}
}
}
else
{
lean_object* v_a_348_; lean_object* v___x_350_; uint8_t v_isShared_351_; uint8_t v_isSharedCheck_355_; 
lean_dec(v_a_331_);
lean_dec(v_a_328_);
v_a_348_ = lean_ctor_get(v___x_332_, 0);
v_isSharedCheck_355_ = !lean_is_exclusive(v___x_332_);
if (v_isSharedCheck_355_ == 0)
{
v___x_350_ = v___x_332_;
v_isShared_351_ = v_isSharedCheck_355_;
goto v_resetjp_349_;
}
else
{
lean_inc(v_a_348_);
lean_dec(v___x_332_);
v___x_350_ = lean_box(0);
v_isShared_351_ = v_isSharedCheck_355_;
goto v_resetjp_349_;
}
v_resetjp_349_:
{
lean_object* v___x_353_; 
if (v_isShared_351_ == 0)
{
v___x_353_ = v___x_350_;
goto v_reusejp_352_;
}
else
{
lean_object* v_reuseFailAlloc_354_; 
v_reuseFailAlloc_354_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_354_, 0, v_a_348_);
v___x_353_ = v_reuseFailAlloc_354_;
goto v_reusejp_352_;
}
v_reusejp_352_:
{
return v___x_353_;
}
}
}
}
else
{
lean_object* v_a_356_; lean_object* v___x_358_; uint8_t v_isShared_359_; uint8_t v_isSharedCheck_363_; 
lean_dec(v_a_328_);
lean_dec(v_head_326_);
v_a_356_ = lean_ctor_get(v___x_330_, 0);
v_isSharedCheck_363_ = !lean_is_exclusive(v___x_330_);
if (v_isSharedCheck_363_ == 0)
{
v___x_358_ = v___x_330_;
v_isShared_359_ = v_isSharedCheck_363_;
goto v_resetjp_357_;
}
else
{
lean_inc(v_a_356_);
lean_dec(v___x_330_);
v___x_358_ = lean_box(0);
v_isShared_359_ = v_isSharedCheck_363_;
goto v_resetjp_357_;
}
v_resetjp_357_:
{
lean_object* v___x_361_; 
if (v_isShared_359_ == 0)
{
v___x_361_ = v___x_358_;
goto v_reusejp_360_;
}
else
{
lean_object* v_reuseFailAlloc_362_; 
v_reuseFailAlloc_362_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_362_, 0, v_a_356_);
v___x_361_ = v_reuseFailAlloc_362_;
goto v_reusejp_360_;
}
v_reusejp_360_:
{
return v___x_361_;
}
}
}
}
else
{
lean_object* v_a_364_; lean_object* v___x_366_; uint8_t v_isShared_367_; uint8_t v_isSharedCheck_371_; 
lean_dec(v_a_328_);
lean_dec(v_head_326_);
lean_dec(v_head_325_);
v_a_364_ = lean_ctor_get(v___x_329_, 0);
v_isSharedCheck_371_ = !lean_is_exclusive(v___x_329_);
if (v_isSharedCheck_371_ == 0)
{
v___x_366_ = v___x_329_;
v_isShared_367_ = v_isSharedCheck_371_;
goto v_resetjp_365_;
}
else
{
lean_inc(v_a_364_);
lean_dec(v___x_329_);
v___x_366_ = lean_box(0);
v_isShared_367_ = v_isSharedCheck_371_;
goto v_resetjp_365_;
}
v_resetjp_365_:
{
lean_object* v___x_369_; 
if (v_isShared_367_ == 0)
{
v___x_369_ = v___x_366_;
goto v_reusejp_368_;
}
else
{
lean_object* v_reuseFailAlloc_370_; 
v_reuseFailAlloc_370_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_370_, 0, v_a_364_);
v___x_369_ = v_reuseFailAlloc_370_;
goto v_reusejp_368_;
}
v_reusejp_368_:
{
return v___x_369_;
}
}
}
}
else
{
lean_object* v_a_372_; lean_object* v___x_374_; uint8_t v_isShared_375_; uint8_t v_isSharedCheck_379_; 
lean_dec(v_head_326_);
lean_dec(v_head_325_);
lean_dec(v_head_324_);
v_a_372_ = lean_ctor_get(v___x_327_, 0);
v_isSharedCheck_379_ = !lean_is_exclusive(v___x_327_);
if (v_isSharedCheck_379_ == 0)
{
v___x_374_ = v___x_327_;
v_isShared_375_ = v_isSharedCheck_379_;
goto v_resetjp_373_;
}
else
{
lean_inc(v_a_372_);
lean_dec(v___x_327_);
v___x_374_ = lean_box(0);
v_isShared_375_ = v_isSharedCheck_379_;
goto v_resetjp_373_;
}
v_resetjp_373_:
{
lean_object* v___x_377_; 
if (v_isShared_375_ == 0)
{
v___x_377_ = v___x_374_;
goto v_reusejp_376_;
}
else
{
lean_object* v_reuseFailAlloc_378_; 
v_reuseFailAlloc_378_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_378_, 0, v_a_372_);
v___x_377_ = v_reuseFailAlloc_378_;
goto v_reusejp_376_;
}
v_reusejp_376_:
{
return v___x_377_;
}
}
}
}
else
{
lean_dec_ref_known(v_tail_321_, 2);
lean_dec_ref_known(v_tail_320_, 2);
lean_dec_ref_known(v_tail_319_, 2);
lean_dec_ref_known(v_args_314_, 2);
goto v___jp_316_;
}
}
else
{
lean_dec(v_tail_321_);
lean_dec_ref_known(v_tail_320_, 2);
lean_dec_ref_known(v_tail_319_, 2);
lean_dec_ref_known(v_args_314_, 2);
goto v___jp_316_;
}
}
else
{
lean_dec(v_tail_320_);
lean_dec_ref_known(v_tail_319_, 2);
lean_dec_ref_known(v_args_314_, 2);
goto v___jp_316_;
}
}
else
{
lean_dec(v_tail_319_);
lean_dec_ref_known(v_args_314_, 2);
goto v___jp_316_;
}
}
else
{
lean_dec(v_args_314_);
goto v___jp_316_;
}
v___jp_316_:
{
lean_object* v___x_317_; lean_object* v___x_318_; 
v___x_317_ = ((lean_object*)(lp_agiBlueprint_F3AuditMain_run___closed__1));
v___x_318_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_318_, 0, v___x_317_);
return v___x_318_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F3AuditMain_run___boxed(lean_object* v_args_380_, lean_object* v_a_381_){
_start:
{
lean_object* v_res_382_; 
v_res_382_ = lp_agiBlueprint_F3AuditMain_run(v_args_380_);
return v_res_382_;
}
}
LEAN_EXPORT lean_object* _lean_main(lean_object* v_args_383_){
_start:
{
lean_object* v___x_385_; 
v___x_385_ = lp_agiBlueprint_F3AuditMain_run(v_args_383_);
return v___x_385_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_main___boxed(lean_object* v_args_386_, lean_object* v_a_387_){
_start:
{
lean_object* v_res_388_; 
v_res_388_ = _lean_main(v_args_386_);
return v_res_388_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_F3Warm(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F3AuditMain(uint8_t builtin) {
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
res = initialize_agiBlueprint_F3Warm(builtin);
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
  res = initialize_agiBlueprint_F3AuditMain(1 /* builtin */);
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
