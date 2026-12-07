// Lean compiler output
// Module: F1AuditMain
// Imports: public import Init public meta import Init public import Target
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
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lean_string_data(lean_object*);
lean_object* l_List_reverse___redArg(lean_object*);
uint8_t lean_uint32_dec_eq(uint32_t, uint32_t);
lean_object* l_List_lengthTR___redArg(lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* lean_nat_mod(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_FullFrontier_signedWeight(uint8_t);
lean_object* l_Int_repr(lean_object*);
lean_object* l_String_intercalate(lean_object*, lean_object*);
lean_object* l_String_Slice_trimAscii(lean_object*);
lean_object* l_String_Slice_toString(lean_object*);
lean_object* l_String_splitOnAux(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_FullFrontier_adapterStep(lean_object*, lean_object*, lean_object*);
uint8_t lp_agiBlueprint_FullFrontier_writeWeight___redArg(lean_object*, lean_object*, uint8_t, lean_object*);
lean_object* lean_string_mk(lean_object*);
uint8_t l_List_isEmpty___redArg(lean_object*);
lean_object* l_String_Slice_toNat_x3f(lean_object*);
lean_object* lean_get_stderr();
lean_object* l_IO_FS_Stream_putStrLn(lean_object*, lean_object*);
lean_object* lean_get_stdin();
lean_object* lean_get_stdout();
LEAN_EXPORT uint32_t lp_agiBlueprint_F1Audit_bitChar(uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_bitChar___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_Bits_encode(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_Bits_encode___boxed(lean_object*);
static const lean_ctor_object lp_agiBlueprint_F1Audit_bit_x3f___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F1Audit_bit_x3f___closed__0 = (const lean_object*)&lp_agiBlueprint_F1Audit_bit_x3f___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_bit_x3f(uint32_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_bit_x3f___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_bits_x3f(lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F1Audit_Bits_word(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_Bits_word___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00F1Audit_signs_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00F1Audit_signs_spec__0___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_F1Audit_signs___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = " "};
static const lean_object* lp_agiBlueprint_F1Audit_signs___closed__0 = (const lean_object*)&lp_agiBlueprint_F1Audit_signs___closed__0_value;
static lean_once_cell_t lp_agiBlueprint_F1Audit_signs___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F1Audit_signs___closed__1;
static lean_once_cell_t lp_agiBlueprint_F1Audit_signs___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F1Audit_signs___closed__2;
static lean_once_cell_t lp_agiBlueprint_F1Audit_signs___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F1Audit_signs___closed__3;
static lean_once_cell_t lp_agiBlueprint_F1Audit_signs___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F1Audit_signs___closed__4;
static lean_once_cell_t lp_agiBlueprint_F1Audit_signs___closed__5_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F1Audit_signs___closed__5;
static lean_once_cell_t lp_agiBlueprint_F1Audit_signs___closed__6_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F1Audit_signs___closed__6;
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_signs(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_signs___boxed(lean_object*);
static const lean_ctor_object lp_agiBlueprint_F1Audit_vote_x3f___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F1Audit_vote_x3f___closed__0 = (const lean_object*)&lp_agiBlueprint_F1Audit_vote_x3f___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_vote_x3f(uint32_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_vote_x3f___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapM_loop___at___00F1Audit_votes_x3f_spec__0(lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_F1Audit_votes_x3f___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "-"};
static const lean_object* lp_agiBlueprint_F1Audit_votes_x3f___closed__0 = (const lean_object*)&lp_agiBlueprint_F1Audit_votes_x3f___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_F1Audit_votes_x3f___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F1Audit_votes_x3f___closed__1 = (const lean_object*)&lp_agiBlueprint_F1Audit_votes_x3f___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_votes_x3f(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_votes_x3f___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00F1Audit_votesText_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_votesText(lean_object*);
static const lean_string_object lp_agiBlueprint_F1Audit_input_x3f___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "N"};
static const lean_object* lp_agiBlueprint_F1Audit_input_x3f___closed__0 = (const lean_object*)&lp_agiBlueprint_F1Audit_input_x3f___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_F1Audit_input_x3f___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F1Audit_input_x3f___closed__1 = (const lean_object*)&lp_agiBlueprint_F1Audit_input_x3f___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_input_x3f(lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint___private_F1AuditMain_0__F1Audit_commit(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1AuditMain_0__F1Audit_commit___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_State_step(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_State_step___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_F1Audit_State_reply___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "STATE"};
static const lean_object* lp_agiBlueprint_F1Audit_State_reply___closed__0 = (const lean_object*)&lp_agiBlueprint_F1Audit_State_reply___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_State_reply(lean_object*);
static const lean_string_object lp_agiBlueprint_F1Audit_command___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "L"};
static const lean_object* lp_agiBlueprint_F1Audit_command___closed__0 = (const lean_object*)&lp_agiBlueprint_F1Audit_command___closed__0_value;
static const lean_string_object lp_agiBlueprint_F1Audit_command___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "S"};
static const lean_object* lp_agiBlueprint_F1Audit_command___closed__1 = (const lean_object*)&lp_agiBlueprint_F1Audit_command___closed__1_value;
static const lean_string_object lp_agiBlueprint_F1Audit_command___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "F"};
static const lean_object* lp_agiBlueprint_F1Audit_command___closed__2 = (const lean_object*)&lp_agiBlueprint_F1Audit_command___closed__2_value;
static const lean_string_object lp_agiBlueprint_F1Audit_command___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "FORWARD "};
static const lean_object* lp_agiBlueprint_F1Audit_command___closed__3 = (const lean_object*)&lp_agiBlueprint_F1Audit_command___closed__3_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_command(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_command___boxed(lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 39, .m_capacity = 39, .m_length = 38, .m_data = "invalid F1 audit command or checkpoint"};
static const lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__0 = (const lean_object*)&lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__1___boxed__const__1;
static lean_once_cell_t lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__1;
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__2___boxed__const__1;
static lean_once_cell_t lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__2;
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_main___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_main___closed__0 = (const lean_object*)&lp_agiBlueprint_main___closed__0_value;
LEAN_EXPORT lean_object* _lean_main();
LEAN_EXPORT lean_object* lp_agiBlueprint_main___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint32_t lp_agiBlueprint_F1Audit_bitChar(uint8_t v_value_1_){
_start:
{
if (v_value_1_ == 0)
{
uint32_t v___x_2_; 
v___x_2_ = 48;
return v___x_2_;
}
else
{
uint32_t v___x_3_; 
v___x_3_ = 49;
return v___x_3_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_bitChar___boxed(lean_object* v_value_4_){
_start:
{
uint8_t v_value_boxed_5_; uint32_t v_res_6_; lean_object* v_r_7_; 
v_value_boxed_5_ = lean_unbox(v_value_4_);
v_res_6_ = lp_agiBlueprint_F1Audit_bitChar(v_value_boxed_5_);
v_r_7_ = lean_box_uint32(v_res_6_);
return v_r_7_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_Bits_encode(lean_object* v_b_8_){
_start:
{
uint8_t v_left_9_; uint8_t v_right_10_; uint8_t v_protectedBit_11_; uint32_t v___x_12_; uint32_t v___x_13_; uint32_t v___x_14_; lean_object* v___x_15_; lean_object* v___x_16_; lean_object* v___x_17_; lean_object* v___x_18_; lean_object* v___x_19_; lean_object* v___x_20_; lean_object* v___x_21_; lean_object* v___x_22_; 
v_left_9_ = lean_ctor_get_uint8(v_b_8_, 0);
v_right_10_ = lean_ctor_get_uint8(v_b_8_, 1);
v_protectedBit_11_ = lean_ctor_get_uint8(v_b_8_, 2);
v___x_12_ = lp_agiBlueprint_F1Audit_bitChar(v_left_9_);
v___x_13_ = lp_agiBlueprint_F1Audit_bitChar(v_right_10_);
v___x_14_ = lp_agiBlueprint_F1Audit_bitChar(v_protectedBit_11_);
v___x_15_ = lean_box(0);
v___x_16_ = lean_box_uint32(v___x_14_);
v___x_17_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_17_, 0, v___x_16_);
lean_ctor_set(v___x_17_, 1, v___x_15_);
v___x_18_ = lean_box_uint32(v___x_13_);
v___x_19_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_19_, 0, v___x_18_);
lean_ctor_set(v___x_19_, 1, v___x_17_);
v___x_20_ = lean_box_uint32(v___x_12_);
v___x_21_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_21_, 0, v___x_20_);
lean_ctor_set(v___x_21_, 1, v___x_19_);
v___x_22_ = lean_string_mk(v___x_21_);
return v___x_22_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_Bits_encode___boxed(lean_object* v_b_23_){
_start:
{
lean_object* v_res_24_; 
v_res_24_ = lp_agiBlueprint_F1Audit_Bits_encode(v_b_23_);
lean_dec_ref(v_b_23_);
return v_res_24_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_bit_x3f(uint32_t v_x_28_){
_start:
{
uint32_t v___x_29_; uint8_t v___x_30_; 
v___x_29_ = 48;
v___x_30_ = lean_uint32_dec_eq(v_x_28_, v___x_29_);
if (v___x_30_ == 0)
{
uint32_t v___x_31_; uint8_t v___x_32_; 
v___x_31_ = 49;
v___x_32_ = lean_uint32_dec_eq(v_x_28_, v___x_31_);
if (v___x_32_ == 0)
{
lean_object* v___x_33_; 
v___x_33_ = lean_box(0);
return v___x_33_;
}
else
{
lean_object* v___x_34_; lean_object* v___x_35_; 
v___x_34_ = lean_box(v___x_32_);
v___x_35_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_35_, 0, v___x_34_);
return v___x_35_;
}
}
else
{
lean_object* v___x_36_; 
v___x_36_ = ((lean_object*)(lp_agiBlueprint_F1Audit_bit_x3f___closed__0));
return v___x_36_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_bit_x3f___boxed(lean_object* v_x_37_){
_start:
{
uint32_t v_x_43__boxed_38_; lean_object* v_res_39_; 
v_x_43__boxed_38_ = lean_unbox_uint32(v_x_37_);
lean_dec(v_x_37_);
v_res_39_ = lp_agiBlueprint_F1Audit_bit_x3f(v_x_43__boxed_38_);
return v_res_39_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_bits_x3f(lean_object* v_s_40_){
_start:
{
lean_object* v___x_41_; 
v___x_41_ = lean_string_data(v_s_40_);
if (lean_obj_tag(v___x_41_) == 1)
{
lean_object* v_tail_42_; 
v_tail_42_ = lean_ctor_get(v___x_41_, 1);
lean_inc(v_tail_42_);
if (lean_obj_tag(v_tail_42_) == 1)
{
lean_object* v_tail_43_; 
v_tail_43_ = lean_ctor_get(v_tail_42_, 1);
lean_inc(v_tail_43_);
if (lean_obj_tag(v_tail_43_) == 1)
{
lean_object* v_tail_44_; 
v_tail_44_ = lean_ctor_get(v_tail_43_, 1);
if (lean_obj_tag(v_tail_44_) == 0)
{
lean_object* v_head_45_; lean_object* v_head_46_; lean_object* v_head_47_; uint32_t v___x_48_; lean_object* v___x_49_; 
v_head_45_ = lean_ctor_get(v___x_41_, 0);
lean_inc(v_head_45_);
lean_dec_ref_known(v___x_41_, 2);
v_head_46_ = lean_ctor_get(v_tail_42_, 0);
lean_inc(v_head_46_);
lean_dec_ref_known(v_tail_42_, 2);
v_head_47_ = lean_ctor_get(v_tail_43_, 0);
lean_inc(v_head_47_);
lean_dec_ref_known(v_tail_43_, 2);
v___x_48_ = lean_unbox_uint32(v_head_45_);
lean_dec(v_head_45_);
v___x_49_ = lp_agiBlueprint_F1Audit_bit_x3f(v___x_48_);
if (lean_obj_tag(v___x_49_) == 0)
{
lean_object* v___x_50_; 
lean_dec(v_head_47_);
lean_dec(v_head_46_);
v___x_50_ = lean_box(0);
return v___x_50_;
}
else
{
lean_object* v_val_51_; uint32_t v___x_52_; lean_object* v___x_53_; 
v_val_51_ = lean_ctor_get(v___x_49_, 0);
lean_inc(v_val_51_);
lean_dec_ref_known(v___x_49_, 1);
v___x_52_ = lean_unbox_uint32(v_head_46_);
lean_dec(v_head_46_);
v___x_53_ = lp_agiBlueprint_F1Audit_bit_x3f(v___x_52_);
if (lean_obj_tag(v___x_53_) == 0)
{
lean_object* v___x_54_; 
lean_dec(v_val_51_);
lean_dec(v_head_47_);
v___x_54_ = lean_box(0);
return v___x_54_;
}
else
{
lean_object* v_val_55_; uint32_t v___x_56_; lean_object* v___x_57_; 
v_val_55_ = lean_ctor_get(v___x_53_, 0);
lean_inc(v_val_55_);
lean_dec_ref_known(v___x_53_, 1);
v___x_56_ = lean_unbox_uint32(v_head_47_);
lean_dec(v_head_47_);
v___x_57_ = lp_agiBlueprint_F1Audit_bit_x3f(v___x_56_);
if (lean_obj_tag(v___x_57_) == 0)
{
lean_object* v___x_58_; 
lean_dec(v_val_55_);
lean_dec(v_val_51_);
v___x_58_ = lean_box(0);
return v___x_58_;
}
else
{
lean_object* v_val_59_; lean_object* v___x_61_; uint8_t v_isShared_62_; uint8_t v_isSharedCheck_70_; 
v_val_59_ = lean_ctor_get(v___x_57_, 0);
v_isSharedCheck_70_ = !lean_is_exclusive(v___x_57_);
if (v_isSharedCheck_70_ == 0)
{
v___x_61_ = v___x_57_;
v_isShared_62_ = v_isSharedCheck_70_;
goto v_resetjp_60_;
}
else
{
lean_inc(v_val_59_);
lean_dec(v___x_57_);
v___x_61_ = lean_box(0);
v_isShared_62_ = v_isSharedCheck_70_;
goto v_resetjp_60_;
}
v_resetjp_60_:
{
lean_object* v___x_63_; uint8_t v___x_64_; uint8_t v___x_65_; uint8_t v___x_66_; lean_object* v___x_68_; 
v___x_63_ = lean_alloc_ctor(0, 0, 3);
v___x_64_ = lean_unbox(v_val_51_);
lean_dec(v_val_51_);
lean_ctor_set_uint8(v___x_63_, 0, v___x_64_);
v___x_65_ = lean_unbox(v_val_55_);
lean_dec(v_val_55_);
lean_ctor_set_uint8(v___x_63_, 1, v___x_65_);
v___x_66_ = lean_unbox(v_val_59_);
lean_dec(v_val_59_);
lean_ctor_set_uint8(v___x_63_, 2, v___x_66_);
if (v_isShared_62_ == 0)
{
lean_ctor_set(v___x_61_, 0, v___x_63_);
v___x_68_ = v___x_61_;
goto v_reusejp_67_;
}
else
{
lean_object* v_reuseFailAlloc_69_; 
v_reuseFailAlloc_69_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_69_, 0, v___x_63_);
v___x_68_ = v_reuseFailAlloc_69_;
goto v_reusejp_67_;
}
v_reusejp_67_:
{
return v___x_68_;
}
}
}
}
}
}
else
{
lean_object* v___x_71_; 
lean_dec_ref_known(v_tail_43_, 2);
lean_dec_ref_known(v_tail_42_, 2);
lean_dec_ref_known(v___x_41_, 2);
v___x_71_ = lean_box(0);
return v___x_71_;
}
}
else
{
lean_object* v___x_72_; 
lean_dec(v_tail_43_);
lean_dec_ref_known(v_tail_42_, 2);
lean_dec_ref_known(v___x_41_, 2);
v___x_72_ = lean_box(0);
return v___x_72_;
}
}
else
{
lean_object* v___x_73_; 
lean_dec_ref_known(v___x_41_, 2);
lean_dec(v_tail_42_);
v___x_73_ = lean_box(0);
return v___x_73_;
}
}
else
{
lean_object* v___x_74_; 
lean_dec(v___x_41_);
v___x_74_ = lean_box(0);
return v___x_74_;
}
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F1Audit_Bits_word(lean_object* v_b_75_, lean_object* v_k_76_){
_start:
{
lean_object* v___x_77_; uint8_t v___x_78_; 
v___x_77_ = lean_unsigned_to_nat(0u);
v___x_78_ = lean_nat_dec_eq(v_k_76_, v___x_77_);
if (v___x_78_ == 0)
{
lean_object* v___x_79_; uint8_t v___x_80_; 
v___x_79_ = lean_unsigned_to_nat(1u);
v___x_80_ = lean_nat_dec_eq(v_k_76_, v___x_79_);
if (v___x_80_ == 0)
{
uint8_t v_protectedBit_81_; 
v_protectedBit_81_ = lean_ctor_get_uint8(v_b_75_, 2);
return v_protectedBit_81_;
}
else
{
uint8_t v_right_82_; 
v_right_82_ = lean_ctor_get_uint8(v_b_75_, 1);
return v_right_82_;
}
}
else
{
uint8_t v_left_83_; 
v_left_83_ = lean_ctor_get_uint8(v_b_75_, 0);
return v_left_83_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_Bits_word___boxed(lean_object* v_b_84_, lean_object* v_k_85_){
_start:
{
uint8_t v_res_86_; lean_object* v_r_87_; 
v_res_86_ = lp_agiBlueprint_F1Audit_Bits_word(v_b_84_, v_k_85_);
lean_dec(v_k_85_);
lean_dec_ref(v_b_84_);
v_r_87_ = lean_box(v_res_86_);
return v_r_87_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00F1Audit_signs_spec__0(lean_object* v_b_88_, lean_object* v_a_89_, lean_object* v_a_90_){
_start:
{
if (lean_obj_tag(v_a_89_) == 0)
{
lean_object* v___x_91_; 
v___x_91_ = l_List_reverse___redArg(v_a_90_);
return v___x_91_;
}
else
{
lean_object* v_head_92_; lean_object* v_tail_93_; lean_object* v___x_95_; uint8_t v_isShared_96_; uint8_t v_isSharedCheck_104_; 
v_head_92_ = lean_ctor_get(v_a_89_, 0);
v_tail_93_ = lean_ctor_get(v_a_89_, 1);
v_isSharedCheck_104_ = !lean_is_exclusive(v_a_89_);
if (v_isSharedCheck_104_ == 0)
{
v___x_95_ = v_a_89_;
v_isShared_96_ = v_isSharedCheck_104_;
goto v_resetjp_94_;
}
else
{
lean_inc(v_tail_93_);
lean_inc(v_head_92_);
lean_dec(v_a_89_);
v___x_95_ = lean_box(0);
v_isShared_96_ = v_isSharedCheck_104_;
goto v_resetjp_94_;
}
v_resetjp_94_:
{
uint8_t v___x_97_; lean_object* v___x_98_; lean_object* v___x_99_; lean_object* v___x_101_; 
v___x_97_ = lp_agiBlueprint_F1Audit_Bits_word(v_b_88_, v_head_92_);
lean_dec(v_head_92_);
v___x_98_ = lp_agiBlueprint_FullFrontier_signedWeight(v___x_97_);
v___x_99_ = l_Int_repr(v___x_98_);
lean_dec(v___x_98_);
if (v_isShared_96_ == 0)
{
lean_ctor_set(v___x_95_, 1, v_a_90_);
lean_ctor_set(v___x_95_, 0, v___x_99_);
v___x_101_ = v___x_95_;
goto v_reusejp_100_;
}
else
{
lean_object* v_reuseFailAlloc_103_; 
v_reuseFailAlloc_103_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_103_, 0, v___x_99_);
lean_ctor_set(v_reuseFailAlloc_103_, 1, v_a_90_);
v___x_101_ = v_reuseFailAlloc_103_;
goto v_reusejp_100_;
}
v_reusejp_100_:
{
v_a_89_ = v_tail_93_;
v_a_90_ = v___x_101_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00F1Audit_signs_spec__0___boxed(lean_object* v_b_105_, lean_object* v_a_106_, lean_object* v_a_107_){
_start:
{
lean_object* v_res_108_; 
v_res_108_ = lp_agiBlueprint_List_mapTR_loop___at___00F1Audit_signs_spec__0(v_b_105_, v_a_106_, v_a_107_);
lean_dec_ref(v_b_105_);
return v_res_108_;
}
}
static lean_object* _init_lp_agiBlueprint_F1Audit_signs___closed__1(void){
_start:
{
lean_object* v___x_110_; lean_object* v___x_111_; lean_object* v___x_112_; 
v___x_110_ = lean_unsigned_to_nat(3u);
v___x_111_ = lean_unsigned_to_nat(0u);
v___x_112_ = lean_nat_mod(v___x_111_, v___x_110_);
return v___x_112_;
}
}
static lean_object* _init_lp_agiBlueprint_F1Audit_signs___closed__2(void){
_start:
{
lean_object* v___x_113_; lean_object* v___x_114_; lean_object* v___x_115_; 
v___x_113_ = lean_unsigned_to_nat(3u);
v___x_114_ = lean_unsigned_to_nat(1u);
v___x_115_ = lean_nat_mod(v___x_114_, v___x_113_);
return v___x_115_;
}
}
static lean_object* _init_lp_agiBlueprint_F1Audit_signs___closed__3(void){
_start:
{
lean_object* v___x_116_; lean_object* v___x_117_; lean_object* v___x_118_; 
v___x_116_ = lean_unsigned_to_nat(3u);
v___x_117_ = lean_unsigned_to_nat(2u);
v___x_118_ = lean_nat_mod(v___x_117_, v___x_116_);
return v___x_118_;
}
}
static lean_object* _init_lp_agiBlueprint_F1Audit_signs___closed__4(void){
_start:
{
lean_object* v___x_119_; lean_object* v___x_120_; lean_object* v___x_121_; 
v___x_119_ = lean_box(0);
v___x_120_ = lean_obj_once(&lp_agiBlueprint_F1Audit_signs___closed__3, &lp_agiBlueprint_F1Audit_signs___closed__3_once, _init_lp_agiBlueprint_F1Audit_signs___closed__3);
v___x_121_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_121_, 0, v___x_120_);
lean_ctor_set(v___x_121_, 1, v___x_119_);
return v___x_121_;
}
}
static lean_object* _init_lp_agiBlueprint_F1Audit_signs___closed__5(void){
_start:
{
lean_object* v___x_122_; lean_object* v___x_123_; lean_object* v___x_124_; 
v___x_122_ = lean_obj_once(&lp_agiBlueprint_F1Audit_signs___closed__4, &lp_agiBlueprint_F1Audit_signs___closed__4_once, _init_lp_agiBlueprint_F1Audit_signs___closed__4);
v___x_123_ = lean_obj_once(&lp_agiBlueprint_F1Audit_signs___closed__2, &lp_agiBlueprint_F1Audit_signs___closed__2_once, _init_lp_agiBlueprint_F1Audit_signs___closed__2);
v___x_124_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_124_, 0, v___x_123_);
lean_ctor_set(v___x_124_, 1, v___x_122_);
return v___x_124_;
}
}
static lean_object* _init_lp_agiBlueprint_F1Audit_signs___closed__6(void){
_start:
{
lean_object* v___x_125_; lean_object* v___x_126_; lean_object* v___x_127_; 
v___x_125_ = lean_obj_once(&lp_agiBlueprint_F1Audit_signs___closed__5, &lp_agiBlueprint_F1Audit_signs___closed__5_once, _init_lp_agiBlueprint_F1Audit_signs___closed__5);
v___x_126_ = lean_obj_once(&lp_agiBlueprint_F1Audit_signs___closed__1, &lp_agiBlueprint_F1Audit_signs___closed__1_once, _init_lp_agiBlueprint_F1Audit_signs___closed__1);
v___x_127_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_127_, 0, v___x_126_);
lean_ctor_set(v___x_127_, 1, v___x_125_);
return v___x_127_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_signs(lean_object* v_b_128_){
_start:
{
lean_object* v___x_129_; lean_object* v___x_130_; lean_object* v___x_131_; lean_object* v___x_132_; lean_object* v___x_133_; 
v___x_129_ = ((lean_object*)(lp_agiBlueprint_F1Audit_signs___closed__0));
v___x_130_ = lean_box(0);
v___x_131_ = lean_obj_once(&lp_agiBlueprint_F1Audit_signs___closed__6, &lp_agiBlueprint_F1Audit_signs___closed__6_once, _init_lp_agiBlueprint_F1Audit_signs___closed__6);
v___x_132_ = lp_agiBlueprint_List_mapTR_loop___at___00F1Audit_signs_spec__0(v_b_128_, v___x_131_, v___x_130_);
v___x_133_ = l_String_intercalate(v___x_129_, v___x_132_);
return v___x_133_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_signs___boxed(lean_object* v_b_134_){
_start:
{
lean_object* v_res_135_; 
v_res_135_ = lp_agiBlueprint_F1Audit_signs(v_b_134_);
lean_dec_ref(v_b_134_);
return v_res_135_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_vote_x3f(uint32_t v_x_138_){
_start:
{
uint32_t v___x_139_; uint8_t v___x_140_; 
v___x_139_ = 69;
v___x_140_ = lean_uint32_dec_eq(v_x_138_, v___x_139_);
if (v___x_140_ == 0)
{
lean_object* v___x_141_; 
v___x_141_ = lp_agiBlueprint_F1Audit_bit_x3f(v_x_138_);
if (lean_obj_tag(v___x_141_) == 0)
{
lean_object* v___x_142_; 
v___x_142_ = lean_box(0);
return v___x_142_;
}
else
{
lean_object* v___x_143_; 
v___x_143_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_143_, 0, v___x_141_);
return v___x_143_;
}
}
else
{
lean_object* v___x_144_; 
v___x_144_ = ((lean_object*)(lp_agiBlueprint_F1Audit_vote_x3f___closed__0));
return v___x_144_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_vote_x3f___boxed(lean_object* v_x_145_){
_start:
{
uint32_t v_x_38__boxed_146_; lean_object* v_res_147_; 
v_x_38__boxed_146_ = lean_unbox_uint32(v_x_145_);
lean_dec(v_x_145_);
v_res_147_ = lp_agiBlueprint_F1Audit_vote_x3f(v_x_38__boxed_146_);
return v_res_147_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapM_loop___at___00F1Audit_votes_x3f_spec__0(lean_object* v_x_148_, lean_object* v_x_149_){
_start:
{
if (lean_obj_tag(v_x_148_) == 0)
{
lean_object* v___x_150_; lean_object* v___x_151_; 
v___x_150_ = l_List_reverse___redArg(v_x_149_);
v___x_151_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_151_, 0, v___x_150_);
return v___x_151_;
}
else
{
lean_object* v_head_152_; lean_object* v_tail_153_; lean_object* v___x_155_; uint8_t v_isShared_156_; uint8_t v_isSharedCheck_165_; 
v_head_152_ = lean_ctor_get(v_x_148_, 0);
v_tail_153_ = lean_ctor_get(v_x_148_, 1);
v_isSharedCheck_165_ = !lean_is_exclusive(v_x_148_);
if (v_isSharedCheck_165_ == 0)
{
v___x_155_ = v_x_148_;
v_isShared_156_ = v_isSharedCheck_165_;
goto v_resetjp_154_;
}
else
{
lean_inc(v_tail_153_);
lean_inc(v_head_152_);
lean_dec(v_x_148_);
v___x_155_ = lean_box(0);
v_isShared_156_ = v_isSharedCheck_165_;
goto v_resetjp_154_;
}
v_resetjp_154_:
{
uint32_t v___x_157_; lean_object* v___x_158_; 
v___x_157_ = lean_unbox_uint32(v_head_152_);
lean_dec(v_head_152_);
v___x_158_ = lp_agiBlueprint_F1Audit_vote_x3f(v___x_157_);
if (lean_obj_tag(v___x_158_) == 0)
{
lean_object* v___x_159_; 
lean_del_object(v___x_155_);
lean_dec(v_tail_153_);
lean_dec(v_x_149_);
v___x_159_ = lean_box(0);
return v___x_159_;
}
else
{
lean_object* v_val_160_; lean_object* v___x_162_; 
v_val_160_ = lean_ctor_get(v___x_158_, 0);
lean_inc(v_val_160_);
lean_dec_ref_known(v___x_158_, 1);
if (v_isShared_156_ == 0)
{
lean_ctor_set(v___x_155_, 1, v_x_149_);
lean_ctor_set(v___x_155_, 0, v_val_160_);
v___x_162_ = v___x_155_;
goto v_reusejp_161_;
}
else
{
lean_object* v_reuseFailAlloc_164_; 
v_reuseFailAlloc_164_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_164_, 0, v_val_160_);
lean_ctor_set(v_reuseFailAlloc_164_, 1, v_x_149_);
v___x_162_ = v_reuseFailAlloc_164_;
goto v_reusejp_161_;
}
v_reusejp_161_:
{
v_x_148_ = v_tail_153_;
v_x_149_ = v___x_162_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_votes_x3f(lean_object* v_width_169_, lean_object* v_s_170_){
_start:
{
lean_object* v___x_171_; uint8_t v___x_172_; 
v___x_171_ = ((lean_object*)(lp_agiBlueprint_F1Audit_votes_x3f___closed__0));
v___x_172_ = lean_string_dec_eq(v_s_170_, v___x_171_);
if (v___x_172_ == 0)
{
lean_object* v___x_173_; lean_object* v___x_174_; uint8_t v___x_175_; 
v___x_173_ = lean_string_utf8_byte_size(v_s_170_);
v___x_174_ = lean_unsigned_to_nat(0u);
v___x_175_ = lean_nat_dec_eq(v___x_173_, v___x_174_);
if (v___x_175_ == 0)
{
lean_object* v___x_176_; lean_object* v___x_177_; lean_object* v___x_178_; 
v___x_176_ = lean_string_data(v_s_170_);
v___x_177_ = lean_box(0);
v___x_178_ = lp_agiBlueprint_List_mapM_loop___at___00F1Audit_votes_x3f_spec__0(v___x_176_, v___x_177_);
if (lean_obj_tag(v___x_178_) == 0)
{
return v___x_178_;
}
else
{
lean_object* v_val_179_; lean_object* v___x_180_; uint8_t v___x_181_; 
v_val_179_ = lean_ctor_get(v___x_178_, 0);
lean_inc(v_val_179_);
v___x_180_ = l_List_lengthTR___redArg(v_val_179_);
lean_dec(v_val_179_);
v___x_181_ = lean_nat_dec_le(v___x_180_, v_width_169_);
lean_dec(v___x_180_);
if (v___x_181_ == 0)
{
lean_object* v___x_182_; 
lean_dec_ref_known(v___x_178_, 1);
v___x_182_ = lean_box(0);
return v___x_182_;
}
else
{
return v___x_178_;
}
}
}
else
{
lean_object* v___x_183_; 
lean_dec_ref(v_s_170_);
v___x_183_ = lean_box(0);
return v___x_183_;
}
}
else
{
lean_object* v___x_184_; 
lean_dec_ref(v_s_170_);
v___x_184_ = ((lean_object*)(lp_agiBlueprint_F1Audit_votes_x3f___closed__1));
return v___x_184_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_votes_x3f___boxed(lean_object* v_width_185_, lean_object* v_s_186_){
_start:
{
lean_object* v_res_187_; 
v_res_187_ = lp_agiBlueprint_F1Audit_votes_x3f(v_width_185_, v_s_186_);
lean_dec(v_width_185_);
return v_res_187_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00F1Audit_votesText_spec__0(lean_object* v_a_188_, lean_object* v_a_189_){
_start:
{
if (lean_obj_tag(v_a_188_) == 0)
{
lean_object* v___x_190_; 
v___x_190_ = l_List_reverse___redArg(v_a_189_);
return v___x_190_;
}
else
{
lean_object* v_head_191_; lean_object* v_tail_192_; lean_object* v___x_194_; uint8_t v_isShared_195_; uint8_t v_isSharedCheck_207_; 
v_head_191_ = lean_ctor_get(v_a_188_, 0);
v_tail_192_ = lean_ctor_get(v_a_188_, 1);
v_isSharedCheck_207_ = !lean_is_exclusive(v_a_188_);
if (v_isSharedCheck_207_ == 0)
{
v___x_194_ = v_a_188_;
v_isShared_195_ = v_isSharedCheck_207_;
goto v_resetjp_193_;
}
else
{
lean_inc(v_tail_192_);
lean_inc(v_head_191_);
lean_dec(v_a_188_);
v___x_194_ = lean_box(0);
v_isShared_195_ = v_isSharedCheck_207_;
goto v_resetjp_193_;
}
v_resetjp_193_:
{
uint32_t v___y_197_; 
if (lean_obj_tag(v_head_191_) == 0)
{
uint32_t v___x_203_; 
v___x_203_ = 69;
v___y_197_ = v___x_203_;
goto v___jp_196_;
}
else
{
lean_object* v_val_204_; uint8_t v___x_205_; uint32_t v___x_206_; 
v_val_204_ = lean_ctor_get(v_head_191_, 0);
lean_inc(v_val_204_);
lean_dec_ref_known(v_head_191_, 1);
v___x_205_ = lean_unbox(v_val_204_);
lean_dec(v_val_204_);
v___x_206_ = lp_agiBlueprint_F1Audit_bitChar(v___x_205_);
v___y_197_ = v___x_206_;
goto v___jp_196_;
}
v___jp_196_:
{
lean_object* v___x_198_; lean_object* v___x_200_; 
v___x_198_ = lean_box_uint32(v___y_197_);
if (v_isShared_195_ == 0)
{
lean_ctor_set(v___x_194_, 1, v_a_189_);
lean_ctor_set(v___x_194_, 0, v___x_198_);
v___x_200_ = v___x_194_;
goto v_reusejp_199_;
}
else
{
lean_object* v_reuseFailAlloc_202_; 
v_reuseFailAlloc_202_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_202_, 0, v___x_198_);
lean_ctor_set(v_reuseFailAlloc_202_, 1, v_a_189_);
v___x_200_ = v_reuseFailAlloc_202_;
goto v_reusejp_199_;
}
v_reusejp_199_:
{
v_a_188_ = v_tail_192_;
v_a_189_ = v___x_200_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_votesText(lean_object* v_xs_208_){
_start:
{
uint8_t v___x_209_; 
v___x_209_ = l_List_isEmpty___redArg(v_xs_208_);
if (v___x_209_ == 0)
{
lean_object* v___x_210_; lean_object* v___x_211_; lean_object* v___x_212_; 
v___x_210_ = lean_box(0);
v___x_211_ = lp_agiBlueprint_List_mapTR_loop___at___00F1Audit_votesText_spec__0(v_xs_208_, v___x_210_);
v___x_212_ = lean_string_mk(v___x_211_);
return v___x_212_;
}
else
{
lean_object* v___x_213_; 
lean_dec(v_xs_208_);
v___x_213_ = ((lean_object*)(lp_agiBlueprint_F1Audit_votes_x3f___closed__0));
return v___x_213_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_input_x3f(lean_object* v_s_217_){
_start:
{
lean_object* v___x_218_; uint8_t v___x_219_; 
v___x_218_ = ((lean_object*)(lp_agiBlueprint_F1Audit_input_x3f___closed__0));
v___x_219_ = lean_string_dec_eq(v_s_217_, v___x_218_);
if (v___x_219_ == 0)
{
lean_object* v___x_220_; 
v___x_220_ = lean_string_data(v_s_217_);
if (lean_obj_tag(v___x_220_) == 1)
{
lean_object* v_tail_221_; 
v_tail_221_ = lean_ctor_get(v___x_220_, 1);
lean_inc(v_tail_221_);
if (lean_obj_tag(v_tail_221_) == 0)
{
lean_object* v_head_222_; uint32_t v___x_223_; lean_object* v___x_224_; 
v_head_222_ = lean_ctor_get(v___x_220_, 0);
lean_inc(v_head_222_);
lean_dec_ref_known(v___x_220_, 2);
v___x_223_ = lean_unbox_uint32(v_head_222_);
lean_dec(v_head_222_);
v___x_224_ = lp_agiBlueprint_F1Audit_vote_x3f(v___x_223_);
if (lean_obj_tag(v___x_224_) == 0)
{
lean_object* v___x_225_; 
v___x_225_ = lean_box(0);
return v___x_225_;
}
else
{
lean_object* v___x_226_; 
v___x_226_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_226_, 0, v___x_224_);
return v___x_226_;
}
}
else
{
lean_object* v___x_227_; 
lean_dec_ref_known(v___x_220_, 2);
lean_dec(v_tail_221_);
v___x_227_ = lean_box(0);
return v___x_227_;
}
}
else
{
lean_object* v___x_228_; 
lean_dec(v___x_220_);
v___x_228_ = lean_box(0);
return v___x_228_;
}
}
else
{
lean_object* v___x_229_; 
lean_dec_ref(v_s_217_);
v___x_229_ = ((lean_object*)(lp_agiBlueprint_F1Audit_input_x3f___closed__1));
return v___x_229_;
}
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint___private_F1AuditMain_0__F1Audit_commit(lean_object* v_width_230_, lean_object* v_k_231_, lean_object* v_w_232_, lean_object* v_arrived_233_, lean_object* v_next_234_, lean_object* v_a_235_){
_start:
{
if (lean_obj_tag(v_arrived_233_) == 0)
{
lean_object* v___x_236_; uint8_t v___x_237_; 
v___x_236_ = lean_apply_1(v_w_232_, v_a_235_);
v___x_237_ = lean_unbox(v___x_236_);
return v___x_237_;
}
else
{
lean_object* v_votes_238_; uint8_t v_weight_239_; lean_object* v___x_240_; uint8_t v___x_241_; 
v_votes_238_ = lean_ctor_get(v_next_234_, 0);
v_weight_239_ = lean_ctor_get_uint8(v_next_234_, sizeof(void*)*1);
v___x_240_ = l_List_lengthTR___redArg(v_votes_238_);
v___x_241_ = lean_nat_dec_eq(v___x_240_, v_width_230_);
lean_dec(v___x_240_);
if (v___x_241_ == 0)
{
lean_object* v___x_242_; uint8_t v___x_243_; 
v___x_242_ = lean_apply_1(v_w_232_, v_a_235_);
v___x_243_ = lean_unbox(v___x_242_);
return v___x_243_;
}
else
{
uint8_t v___x_244_; 
v___x_244_ = lp_agiBlueprint_FullFrontier_writeWeight___redArg(v_w_232_, v_k_231_, v_weight_239_, v_a_235_);
return v___x_244_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1AuditMain_0__F1Audit_commit___boxed(lean_object* v_width_245_, lean_object* v_k_246_, lean_object* v_w_247_, lean_object* v_arrived_248_, lean_object* v_next_249_, lean_object* v_a_250_){
_start:
{
uint8_t v_res_251_; lean_object* v_r_252_; 
v_res_251_ = lp_agiBlueprint___private_F1AuditMain_0__F1Audit_commit(v_width_245_, v_k_246_, v_w_247_, v_arrived_248_, v_next_249_, v_a_250_);
lean_dec_ref(v_next_249_);
lean_dec(v_arrived_248_);
lean_dec(v_k_246_);
lean_dec(v_width_245_);
v_r_252_ = lean_box(v_res_251_);
return v_r_252_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_State_step(lean_object* v_s_253_, lean_object* v_a_254_, lean_object* v_b_255_){
_start:
{
lean_object* v_bits_256_; lean_object* v_width_257_; lean_object* v_leftVotes_258_; lean_object* v_rightVotes_259_; lean_object* v___x_261_; uint8_t v_isShared_262_; uint8_t v_isSharedCheck_283_; 
v_bits_256_ = lean_ctor_get(v_s_253_, 1);
v_width_257_ = lean_ctor_get(v_s_253_, 0);
v_leftVotes_258_ = lean_ctor_get(v_s_253_, 2);
v_rightVotes_259_ = lean_ctor_get(v_s_253_, 3);
v_isSharedCheck_283_ = !lean_is_exclusive(v_s_253_);
if (v_isSharedCheck_283_ == 0)
{
v___x_261_ = v_s_253_;
v_isShared_262_ = v_isSharedCheck_283_;
goto v_resetjp_260_;
}
else
{
lean_inc(v_rightVotes_259_);
lean_inc(v_leftVotes_258_);
lean_inc(v_bits_256_);
lean_inc(v_width_257_);
lean_dec(v_s_253_);
v___x_261_ = lean_box(0);
v_isShared_262_ = v_isSharedCheck_283_;
goto v_resetjp_260_;
}
v_resetjp_260_:
{
uint8_t v_left_263_; uint8_t v_right_264_; lean_object* v___x_265_; lean_object* v_left_266_; lean_object* v___x_267_; lean_object* v_right_268_; lean_object* v___x_269_; lean_object* v___x_270_; lean_object* v_w_271_; lean_object* v___x_272_; uint8_t v___x_273_; lean_object* v_votes_274_; lean_object* v_votes_275_; uint8_t v___x_276_; lean_object* v___x_277_; uint8_t v___x_278_; lean_object* v___x_279_; lean_object* v___x_281_; 
v_left_263_ = lean_ctor_get_uint8(v_bits_256_, 0);
v_right_264_ = lean_ctor_get_uint8(v_bits_256_, 1);
v___x_265_ = lean_alloc_ctor(0, 1, 1);
lean_ctor_set(v___x_265_, 0, v_leftVotes_258_);
lean_ctor_set_uint8(v___x_265_, sizeof(void*)*1, v_left_263_);
lean_inc_n(v_width_257_, 3);
v_left_266_ = lp_agiBlueprint_FullFrontier_adapterStep(v_width_257_, v___x_265_, v_a_254_);
v___x_267_ = lean_alloc_ctor(0, 1, 1);
lean_ctor_set(v___x_267_, 0, v_rightVotes_259_);
lean_ctor_set_uint8(v___x_267_, sizeof(void*)*1, v_right_264_);
v_right_268_ = lp_agiBlueprint_FullFrontier_adapterStep(v_width_257_, v___x_267_, v_b_255_);
v___x_269_ = lean_obj_once(&lp_agiBlueprint_F1Audit_signs___closed__1, &lp_agiBlueprint_F1Audit_signs___closed__1_once, _init_lp_agiBlueprint_F1Audit_signs___closed__1);
v___x_270_ = lean_alloc_closure((void*)(lp_agiBlueprint_F1Audit_Bits_word___boxed), 2, 1);
lean_closure_set(v___x_270_, 0, v_bits_256_);
lean_inc_ref(v_left_266_);
v_w_271_ = lean_alloc_closure((void*)(lp_agiBlueprint___private_F1AuditMain_0__F1Audit_commit___boxed), 6, 5);
lean_closure_set(v_w_271_, 0, v_width_257_);
lean_closure_set(v_w_271_, 1, v___x_269_);
lean_closure_set(v_w_271_, 2, v___x_270_);
lean_closure_set(v_w_271_, 3, v_a_254_);
lean_closure_set(v_w_271_, 4, v_left_266_);
v___x_272_ = lean_obj_once(&lp_agiBlueprint_F1Audit_signs___closed__2, &lp_agiBlueprint_F1Audit_signs___closed__2_once, _init_lp_agiBlueprint_F1Audit_signs___closed__2);
lean_inc_ref_n(v_w_271_, 2);
v___x_273_ = lp_agiBlueprint___private_F1AuditMain_0__F1Audit_commit(v_width_257_, v___x_272_, v_w_271_, v_b_255_, v_right_268_, v___x_269_);
v_votes_274_ = lean_ctor_get(v_left_266_, 0);
lean_inc(v_votes_274_);
lean_dec_ref(v_left_266_);
v_votes_275_ = lean_ctor_get(v_right_268_, 0);
lean_inc(v_votes_275_);
v___x_276_ = lp_agiBlueprint___private_F1AuditMain_0__F1Audit_commit(v_width_257_, v___x_272_, v_w_271_, v_b_255_, v_right_268_, v___x_272_);
v___x_277_ = lean_obj_once(&lp_agiBlueprint_F1Audit_signs___closed__3, &lp_agiBlueprint_F1Audit_signs___closed__3_once, _init_lp_agiBlueprint_F1Audit_signs___closed__3);
v___x_278_ = lp_agiBlueprint___private_F1AuditMain_0__F1Audit_commit(v_width_257_, v___x_272_, v_w_271_, v_b_255_, v_right_268_, v___x_277_);
lean_dec_ref(v_right_268_);
v___x_279_ = lean_alloc_ctor(0, 0, 3);
lean_ctor_set_uint8(v___x_279_, 0, v___x_273_);
lean_ctor_set_uint8(v___x_279_, 1, v___x_276_);
lean_ctor_set_uint8(v___x_279_, 2, v___x_278_);
if (v_isShared_262_ == 0)
{
lean_ctor_set(v___x_261_, 3, v_votes_275_);
lean_ctor_set(v___x_261_, 2, v_votes_274_);
lean_ctor_set(v___x_261_, 1, v___x_279_);
v___x_281_ = v___x_261_;
goto v_reusejp_280_;
}
else
{
lean_object* v_reuseFailAlloc_282_; 
v_reuseFailAlloc_282_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v_reuseFailAlloc_282_, 0, v_width_257_);
lean_ctor_set(v_reuseFailAlloc_282_, 1, v___x_279_);
lean_ctor_set(v_reuseFailAlloc_282_, 2, v_votes_274_);
lean_ctor_set(v_reuseFailAlloc_282_, 3, v_votes_275_);
v___x_281_ = v_reuseFailAlloc_282_;
goto v_reusejp_280_;
}
v_reusejp_280_:
{
return v___x_281_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_State_step___boxed(lean_object* v_s_284_, lean_object* v_a_285_, lean_object* v_b_286_){
_start:
{
lean_object* v_res_287_; 
v_res_287_ = lp_agiBlueprint_F1Audit_State_step(v_s_284_, v_a_285_, v_b_286_);
lean_dec(v_b_286_);
return v_res_287_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_State_reply(lean_object* v_s_289_){
_start:
{
lean_object* v_bits_290_; lean_object* v_leftVotes_291_; lean_object* v_rightVotes_292_; lean_object* v___x_293_; lean_object* v___x_294_; lean_object* v___x_295_; lean_object* v___x_296_; lean_object* v___x_297_; lean_object* v___x_298_; lean_object* v___x_299_; lean_object* v___x_300_; lean_object* v___x_301_; lean_object* v___x_302_; lean_object* v___x_303_; lean_object* v___x_304_; lean_object* v___x_305_; 
v_bits_290_ = lean_ctor_get(v_s_289_, 1);
lean_inc_ref(v_bits_290_);
v_leftVotes_291_ = lean_ctor_get(v_s_289_, 2);
lean_inc(v_leftVotes_291_);
v_rightVotes_292_ = lean_ctor_get(v_s_289_, 3);
lean_inc(v_rightVotes_292_);
lean_dec_ref(v_s_289_);
v___x_293_ = ((lean_object*)(lp_agiBlueprint_F1Audit_signs___closed__0));
v___x_294_ = ((lean_object*)(lp_agiBlueprint_F1Audit_State_reply___closed__0));
v___x_295_ = lp_agiBlueprint_F1Audit_Bits_encode(v_bits_290_);
v___x_296_ = lp_agiBlueprint_F1Audit_votesText(v_leftVotes_291_);
v___x_297_ = lp_agiBlueprint_F1Audit_votesText(v_rightVotes_292_);
v___x_298_ = lp_agiBlueprint_F1Audit_signs(v_bits_290_);
lean_dec_ref(v_bits_290_);
v___x_299_ = lean_box(0);
v___x_300_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_300_, 0, v___x_298_);
lean_ctor_set(v___x_300_, 1, v___x_299_);
v___x_301_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_301_, 0, v___x_297_);
lean_ctor_set(v___x_301_, 1, v___x_300_);
v___x_302_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_302_, 0, v___x_296_);
lean_ctor_set(v___x_302_, 1, v___x_301_);
v___x_303_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_303_, 0, v___x_295_);
lean_ctor_set(v___x_303_, 1, v___x_302_);
v___x_304_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_304_, 0, v___x_294_);
lean_ctor_set(v___x_304_, 1, v___x_303_);
v___x_305_ = l_String_intercalate(v___x_293_, v___x_304_);
return v___x_305_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_command(lean_object* v_state_310_, lean_object* v_line_311_){
_start:
{
lean_object* v___x_312_; lean_object* v___x_313_; lean_object* v___x_314_; lean_object* v___x_315_; 
v___x_312_ = ((lean_object*)(lp_agiBlueprint_F1Audit_signs___closed__0));
v___x_313_ = lean_unsigned_to_nat(0u);
v___x_314_ = lean_box(0);
v___x_315_ = l_String_splitOnAux(v_line_311_, v___x_312_, v___x_313_, v___x_313_, v___x_313_, v___x_314_);
if (lean_obj_tag(v___x_315_) == 1)
{
lean_object* v_head_316_; lean_object* v_tail_317_; lean_object* v___x_318_; uint8_t v___x_319_; 
v_head_316_ = lean_ctor_get(v___x_315_, 0);
lean_inc(v_head_316_);
v_tail_317_ = lean_ctor_get(v___x_315_, 1);
lean_inc(v_tail_317_);
lean_dec_ref_known(v___x_315_, 2);
v___x_318_ = ((lean_object*)(lp_agiBlueprint_F1Audit_command___closed__0));
v___x_319_ = lean_string_dec_eq(v_head_316_, v___x_318_);
if (v___x_319_ == 0)
{
lean_object* v___x_320_; uint8_t v___x_321_; 
v___x_320_ = ((lean_object*)(lp_agiBlueprint_F1Audit_command___closed__1));
v___x_321_ = lean_string_dec_eq(v_head_316_, v___x_320_);
if (v___x_321_ == 0)
{
lean_object* v___x_322_; uint8_t v___x_323_; 
v___x_322_ = ((lean_object*)(lp_agiBlueprint_F1Audit_command___closed__2));
v___x_323_ = lean_string_dec_eq(v_head_316_, v___x_322_);
lean_dec(v_head_316_);
if (v___x_323_ == 0)
{
lean_object* v___x_324_; 
lean_dec(v_tail_317_);
lean_dec(v_state_310_);
v___x_324_ = lean_box(0);
return v___x_324_;
}
else
{
if (lean_obj_tag(v_tail_317_) == 1)
{
lean_object* v_tail_325_; 
v_tail_325_ = lean_ctor_get(v_tail_317_, 1);
if (lean_obj_tag(v_tail_325_) == 0)
{
lean_object* v_head_326_; lean_object* v___x_328_; uint8_t v_isShared_329_; uint8_t v_isSharedCheck_346_; 
v_head_326_ = lean_ctor_get(v_tail_317_, 0);
v_isSharedCheck_346_ = !lean_is_exclusive(v_tail_317_);
if (v_isSharedCheck_346_ == 0)
{
lean_object* v_unused_347_; 
v_unused_347_ = lean_ctor_get(v_tail_317_, 1);
lean_dec(v_unused_347_);
v___x_328_ = v_tail_317_;
v_isShared_329_ = v_isSharedCheck_346_;
goto v_resetjp_327_;
}
else
{
lean_inc(v_head_326_);
lean_dec(v_tail_317_);
v___x_328_ = lean_box(0);
v_isShared_329_ = v_isSharedCheck_346_;
goto v_resetjp_327_;
}
v_resetjp_327_:
{
lean_object* v___x_330_; 
v___x_330_ = lp_agiBlueprint_F1Audit_bits_x3f(v_head_326_);
if (lean_obj_tag(v___x_330_) == 0)
{
lean_object* v___x_331_; 
lean_del_object(v___x_328_);
lean_dec(v_state_310_);
v___x_331_ = lean_box(0);
return v___x_331_;
}
else
{
lean_object* v_val_332_; lean_object* v___x_334_; uint8_t v_isShared_335_; uint8_t v_isSharedCheck_345_; 
v_val_332_ = lean_ctor_get(v___x_330_, 0);
v_isSharedCheck_345_ = !lean_is_exclusive(v___x_330_);
if (v_isSharedCheck_345_ == 0)
{
v___x_334_ = v___x_330_;
v_isShared_335_ = v_isSharedCheck_345_;
goto v_resetjp_333_;
}
else
{
lean_inc(v_val_332_);
lean_dec(v___x_330_);
v___x_334_ = lean_box(0);
v_isShared_335_ = v_isSharedCheck_345_;
goto v_resetjp_333_;
}
v_resetjp_333_:
{
lean_object* v___x_336_; lean_object* v___x_337_; lean_object* v___x_338_; lean_object* v___x_340_; 
v___x_336_ = ((lean_object*)(lp_agiBlueprint_F1Audit_command___closed__3));
v___x_337_ = lp_agiBlueprint_F1Audit_signs(v_val_332_);
lean_dec(v_val_332_);
v___x_338_ = lean_string_append(v___x_336_, v___x_337_);
lean_dec_ref(v___x_337_);
if (v_isShared_329_ == 0)
{
lean_ctor_set_tag(v___x_328_, 0);
lean_ctor_set(v___x_328_, 1, v___x_338_);
lean_ctor_set(v___x_328_, 0, v_state_310_);
v___x_340_ = v___x_328_;
goto v_reusejp_339_;
}
else
{
lean_object* v_reuseFailAlloc_344_; 
v_reuseFailAlloc_344_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_344_, 0, v_state_310_);
lean_ctor_set(v_reuseFailAlloc_344_, 1, v___x_338_);
v___x_340_ = v_reuseFailAlloc_344_;
goto v_reusejp_339_;
}
v_reusejp_339_:
{
lean_object* v___x_342_; 
if (v_isShared_335_ == 0)
{
lean_ctor_set(v___x_334_, 0, v___x_340_);
v___x_342_ = v___x_334_;
goto v_reusejp_341_;
}
else
{
lean_object* v_reuseFailAlloc_343_; 
v_reuseFailAlloc_343_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_343_, 0, v___x_340_);
v___x_342_ = v_reuseFailAlloc_343_;
goto v_reusejp_341_;
}
v_reusejp_341_:
{
return v___x_342_;
}
}
}
}
}
}
else
{
lean_object* v___x_348_; 
lean_dec_ref_known(v_tail_317_, 2);
lean_dec(v_state_310_);
v___x_348_ = lean_box(0);
return v___x_348_;
}
}
else
{
lean_object* v___x_349_; 
lean_dec(v_tail_317_);
lean_dec(v_state_310_);
v___x_349_ = lean_box(0);
return v___x_349_;
}
}
}
else
{
lean_dec(v_head_316_);
if (lean_obj_tag(v_tail_317_) == 1)
{
lean_object* v_tail_350_; 
v_tail_350_ = lean_ctor_get(v_tail_317_, 1);
lean_inc(v_tail_350_);
if (lean_obj_tag(v_tail_350_) == 1)
{
lean_object* v_tail_351_; 
v_tail_351_ = lean_ctor_get(v_tail_350_, 1);
if (lean_obj_tag(v_tail_351_) == 0)
{
if (lean_obj_tag(v_state_310_) == 0)
{
lean_object* v___x_352_; 
lean_dec_ref_known(v_tail_350_, 2);
lean_dec_ref_known(v_tail_317_, 2);
v___x_352_ = lean_box(0);
return v___x_352_;
}
else
{
lean_object* v_head_353_; lean_object* v_head_354_; lean_object* v___x_356_; uint8_t v_isShared_357_; uint8_t v_isSharedCheck_384_; 
v_head_353_ = lean_ctor_get(v_tail_317_, 0);
lean_inc(v_head_353_);
lean_dec_ref_known(v_tail_317_, 2);
v_head_354_ = lean_ctor_get(v_tail_350_, 0);
v_isSharedCheck_384_ = !lean_is_exclusive(v_tail_350_);
if (v_isSharedCheck_384_ == 0)
{
lean_object* v_unused_385_; 
v_unused_385_ = lean_ctor_get(v_tail_350_, 1);
lean_dec(v_unused_385_);
v___x_356_ = v_tail_350_;
v_isShared_357_ = v_isSharedCheck_384_;
goto v_resetjp_355_;
}
else
{
lean_inc(v_head_354_);
lean_dec(v_tail_350_);
v___x_356_ = lean_box(0);
v_isShared_357_ = v_isSharedCheck_384_;
goto v_resetjp_355_;
}
v_resetjp_355_:
{
lean_object* v_val_358_; lean_object* v___x_359_; 
v_val_358_ = lean_ctor_get(v_state_310_, 0);
lean_inc(v_val_358_);
lean_dec_ref_known(v_state_310_, 1);
v___x_359_ = lp_agiBlueprint_F1Audit_input_x3f(v_head_353_);
if (lean_obj_tag(v___x_359_) == 0)
{
lean_object* v___x_360_; 
lean_dec(v_val_358_);
lean_del_object(v___x_356_);
lean_dec(v_head_354_);
v___x_360_ = lean_box(0);
return v___x_360_;
}
else
{
lean_object* v_val_361_; lean_object* v___x_363_; uint8_t v_isShared_364_; uint8_t v_isSharedCheck_383_; 
v_val_361_ = lean_ctor_get(v___x_359_, 0);
v_isSharedCheck_383_ = !lean_is_exclusive(v___x_359_);
if (v_isSharedCheck_383_ == 0)
{
v___x_363_ = v___x_359_;
v_isShared_364_ = v_isSharedCheck_383_;
goto v_resetjp_362_;
}
else
{
lean_inc(v_val_361_);
lean_dec(v___x_359_);
v___x_363_ = lean_box(0);
v_isShared_364_ = v_isSharedCheck_383_;
goto v_resetjp_362_;
}
v_resetjp_362_:
{
lean_object* v___x_365_; 
v___x_365_ = lp_agiBlueprint_F1Audit_input_x3f(v_head_354_);
if (lean_obj_tag(v___x_365_) == 0)
{
lean_object* v___x_366_; 
lean_del_object(v___x_363_);
lean_dec(v_val_361_);
lean_dec(v_val_358_);
lean_del_object(v___x_356_);
v___x_366_ = lean_box(0);
return v___x_366_;
}
else
{
lean_object* v_val_367_; lean_object* v___x_369_; uint8_t v_isShared_370_; uint8_t v_isSharedCheck_382_; 
v_val_367_ = lean_ctor_get(v___x_365_, 0);
v_isSharedCheck_382_ = !lean_is_exclusive(v___x_365_);
if (v_isSharedCheck_382_ == 0)
{
v___x_369_ = v___x_365_;
v_isShared_370_ = v_isSharedCheck_382_;
goto v_resetjp_368_;
}
else
{
lean_inc(v_val_367_);
lean_dec(v___x_365_);
v___x_369_ = lean_box(0);
v_isShared_370_ = v_isSharedCheck_382_;
goto v_resetjp_368_;
}
v_resetjp_368_:
{
lean_object* v___x_371_; lean_object* v___x_373_; 
v___x_371_ = lp_agiBlueprint_F1Audit_State_step(v_val_358_, v_val_361_, v_val_367_);
lean_dec(v_val_367_);
lean_inc_ref(v___x_371_);
if (v_isShared_370_ == 0)
{
lean_ctor_set(v___x_369_, 0, v___x_371_);
v___x_373_ = v___x_369_;
goto v_reusejp_372_;
}
else
{
lean_object* v_reuseFailAlloc_381_; 
v_reuseFailAlloc_381_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_381_, 0, v___x_371_);
v___x_373_ = v_reuseFailAlloc_381_;
goto v_reusejp_372_;
}
v_reusejp_372_:
{
lean_object* v___x_374_; lean_object* v___x_376_; 
v___x_374_ = lp_agiBlueprint_F1Audit_State_reply(v___x_371_);
if (v_isShared_357_ == 0)
{
lean_ctor_set_tag(v___x_356_, 0);
lean_ctor_set(v___x_356_, 1, v___x_374_);
lean_ctor_set(v___x_356_, 0, v___x_373_);
v___x_376_ = v___x_356_;
goto v_reusejp_375_;
}
else
{
lean_object* v_reuseFailAlloc_380_; 
v_reuseFailAlloc_380_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_380_, 0, v___x_373_);
lean_ctor_set(v_reuseFailAlloc_380_, 1, v___x_374_);
v___x_376_ = v_reuseFailAlloc_380_;
goto v_reusejp_375_;
}
v_reusejp_375_:
{
lean_object* v___x_378_; 
if (v_isShared_364_ == 0)
{
lean_ctor_set(v___x_363_, 0, v___x_376_);
v___x_378_ = v___x_363_;
goto v_reusejp_377_;
}
else
{
lean_object* v_reuseFailAlloc_379_; 
v_reuseFailAlloc_379_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_379_, 0, v___x_376_);
v___x_378_ = v_reuseFailAlloc_379_;
goto v_reusejp_377_;
}
v_reusejp_377_:
{
return v___x_378_;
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
else
{
lean_object* v___x_386_; 
lean_dec_ref_known(v_tail_350_, 2);
lean_dec_ref_known(v_tail_317_, 2);
lean_dec(v_state_310_);
v___x_386_ = lean_box(0);
return v___x_386_;
}
}
else
{
lean_object* v___x_387_; 
lean_dec(v_tail_350_);
lean_dec_ref_known(v_tail_317_, 2);
lean_dec(v_state_310_);
v___x_387_ = lean_box(0);
return v___x_387_;
}
}
else
{
lean_object* v___x_388_; 
lean_dec(v_tail_317_);
lean_dec(v_state_310_);
v___x_388_ = lean_box(0);
return v___x_388_;
}
}
}
else
{
lean_dec(v_head_316_);
lean_dec(v_state_310_);
if (lean_obj_tag(v_tail_317_) == 1)
{
lean_object* v_tail_389_; 
v_tail_389_ = lean_ctor_get(v_tail_317_, 1);
lean_inc(v_tail_389_);
if (lean_obj_tag(v_tail_389_) == 1)
{
lean_object* v_tail_390_; 
v_tail_390_ = lean_ctor_get(v_tail_389_, 1);
lean_inc(v_tail_390_);
if (lean_obj_tag(v_tail_390_) == 1)
{
lean_object* v_tail_391_; 
v_tail_391_ = lean_ctor_get(v_tail_390_, 1);
lean_inc(v_tail_391_);
if (lean_obj_tag(v_tail_391_) == 1)
{
lean_object* v_tail_392_; 
v_tail_392_ = lean_ctor_get(v_tail_391_, 1);
if (lean_obj_tag(v_tail_392_) == 0)
{
lean_object* v_head_393_; lean_object* v_head_394_; lean_object* v_head_395_; lean_object* v_head_396_; lean_object* v___x_398_; uint8_t v_isShared_399_; uint8_t v_isSharedCheck_435_; 
v_head_393_ = lean_ctor_get(v_tail_317_, 0);
lean_inc(v_head_393_);
lean_dec_ref_known(v_tail_317_, 2);
v_head_394_ = lean_ctor_get(v_tail_389_, 0);
lean_inc(v_head_394_);
lean_dec_ref_known(v_tail_389_, 2);
v_head_395_ = lean_ctor_get(v_tail_390_, 0);
lean_inc(v_head_395_);
lean_dec_ref_known(v_tail_390_, 2);
v_head_396_ = lean_ctor_get(v_tail_391_, 0);
v_isSharedCheck_435_ = !lean_is_exclusive(v_tail_391_);
if (v_isSharedCheck_435_ == 0)
{
lean_object* v_unused_436_; 
v_unused_436_ = lean_ctor_get(v_tail_391_, 1);
lean_dec(v_unused_436_);
v___x_398_ = v_tail_391_;
v_isShared_399_ = v_isSharedCheck_435_;
goto v_resetjp_397_;
}
else
{
lean_inc(v_head_396_);
lean_dec(v_tail_391_);
v___x_398_ = lean_box(0);
v_isShared_399_ = v_isSharedCheck_435_;
goto v_resetjp_397_;
}
v_resetjp_397_:
{
lean_object* v___x_400_; lean_object* v___x_401_; lean_object* v___x_402_; 
v___x_400_ = lean_string_utf8_byte_size(v_head_393_);
v___x_401_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_401_, 0, v_head_393_);
lean_ctor_set(v___x_401_, 1, v___x_313_);
lean_ctor_set(v___x_401_, 2, v___x_400_);
v___x_402_ = l_String_Slice_toNat_x3f(v___x_401_);
lean_dec_ref_known(v___x_401_, 3);
if (lean_obj_tag(v___x_402_) == 0)
{
lean_object* v___x_403_; 
lean_del_object(v___x_398_);
lean_dec(v_head_396_);
lean_dec(v_head_395_);
lean_dec(v_head_394_);
v___x_403_ = lean_box(0);
return v___x_403_;
}
else
{
lean_object* v_val_404_; uint8_t v___x_405_; 
v_val_404_ = lean_ctor_get(v___x_402_, 0);
lean_inc(v_val_404_);
lean_dec_ref_known(v___x_402_, 1);
v___x_405_ = lean_nat_dec_eq(v_val_404_, v___x_313_);
if (v___x_405_ == 0)
{
lean_object* v___x_406_; 
v___x_406_ = lp_agiBlueprint_F1Audit_bits_x3f(v_head_394_);
if (lean_obj_tag(v___x_406_) == 0)
{
lean_object* v___x_407_; 
lean_dec(v_val_404_);
lean_del_object(v___x_398_);
lean_dec(v_head_396_);
lean_dec(v_head_395_);
v___x_407_ = lean_box(0);
return v___x_407_;
}
else
{
lean_object* v_val_408_; lean_object* v___x_409_; 
v_val_408_ = lean_ctor_get(v___x_406_, 0);
lean_inc(v_val_408_);
lean_dec_ref_known(v___x_406_, 1);
v___x_409_ = lp_agiBlueprint_F1Audit_votes_x3f(v_val_404_, v_head_395_);
if (lean_obj_tag(v___x_409_) == 0)
{
lean_object* v___x_410_; 
lean_dec(v_val_408_);
lean_dec(v_val_404_);
lean_del_object(v___x_398_);
lean_dec(v_head_396_);
v___x_410_ = lean_box(0);
return v___x_410_;
}
else
{
lean_object* v_val_411_; lean_object* v___x_413_; uint8_t v_isShared_414_; uint8_t v_isSharedCheck_433_; 
v_val_411_ = lean_ctor_get(v___x_409_, 0);
v_isSharedCheck_433_ = !lean_is_exclusive(v___x_409_);
if (v_isSharedCheck_433_ == 0)
{
v___x_413_ = v___x_409_;
v_isShared_414_ = v_isSharedCheck_433_;
goto v_resetjp_412_;
}
else
{
lean_inc(v_val_411_);
lean_dec(v___x_409_);
v___x_413_ = lean_box(0);
v_isShared_414_ = v_isSharedCheck_433_;
goto v_resetjp_412_;
}
v_resetjp_412_:
{
lean_object* v___x_415_; 
v___x_415_ = lp_agiBlueprint_F1Audit_votes_x3f(v_val_404_, v_head_396_);
if (lean_obj_tag(v___x_415_) == 0)
{
lean_object* v___x_416_; 
lean_del_object(v___x_413_);
lean_dec(v_val_411_);
lean_dec(v_val_408_);
lean_dec(v_val_404_);
lean_del_object(v___x_398_);
v___x_416_ = lean_box(0);
return v___x_416_;
}
else
{
lean_object* v_val_417_; lean_object* v___x_419_; uint8_t v_isShared_420_; uint8_t v_isSharedCheck_432_; 
v_val_417_ = lean_ctor_get(v___x_415_, 0);
v_isSharedCheck_432_ = !lean_is_exclusive(v___x_415_);
if (v_isSharedCheck_432_ == 0)
{
v___x_419_ = v___x_415_;
v_isShared_420_ = v_isSharedCheck_432_;
goto v_resetjp_418_;
}
else
{
lean_inc(v_val_417_);
lean_dec(v___x_415_);
v___x_419_ = lean_box(0);
v_isShared_420_ = v_isSharedCheck_432_;
goto v_resetjp_418_;
}
v_resetjp_418_:
{
lean_object* v___x_421_; lean_object* v___x_423_; 
v___x_421_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v___x_421_, 0, v_val_404_);
lean_ctor_set(v___x_421_, 1, v_val_408_);
lean_ctor_set(v___x_421_, 2, v_val_411_);
lean_ctor_set(v___x_421_, 3, v_val_417_);
lean_inc_ref(v___x_421_);
if (v_isShared_420_ == 0)
{
lean_ctor_set(v___x_419_, 0, v___x_421_);
v___x_423_ = v___x_419_;
goto v_reusejp_422_;
}
else
{
lean_object* v_reuseFailAlloc_431_; 
v_reuseFailAlloc_431_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_431_, 0, v___x_421_);
v___x_423_ = v_reuseFailAlloc_431_;
goto v_reusejp_422_;
}
v_reusejp_422_:
{
lean_object* v___x_424_; lean_object* v___x_426_; 
v___x_424_ = lp_agiBlueprint_F1Audit_State_reply(v___x_421_);
if (v_isShared_399_ == 0)
{
lean_ctor_set_tag(v___x_398_, 0);
lean_ctor_set(v___x_398_, 1, v___x_424_);
lean_ctor_set(v___x_398_, 0, v___x_423_);
v___x_426_ = v___x_398_;
goto v_reusejp_425_;
}
else
{
lean_object* v_reuseFailAlloc_430_; 
v_reuseFailAlloc_430_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_430_, 0, v___x_423_);
lean_ctor_set(v_reuseFailAlloc_430_, 1, v___x_424_);
v___x_426_ = v_reuseFailAlloc_430_;
goto v_reusejp_425_;
}
v_reusejp_425_:
{
lean_object* v___x_428_; 
if (v_isShared_414_ == 0)
{
lean_ctor_set(v___x_413_, 0, v___x_426_);
v___x_428_ = v___x_413_;
goto v_reusejp_427_;
}
else
{
lean_object* v_reuseFailAlloc_429_; 
v_reuseFailAlloc_429_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_429_, 0, v___x_426_);
v___x_428_ = v_reuseFailAlloc_429_;
goto v_reusejp_427_;
}
v_reusejp_427_:
{
return v___x_428_;
}
}
}
}
}
}
}
}
}
else
{
lean_object* v___x_434_; 
lean_dec(v_val_404_);
lean_del_object(v___x_398_);
lean_dec(v_head_396_);
lean_dec(v_head_395_);
lean_dec(v_head_394_);
v___x_434_ = lean_box(0);
return v___x_434_;
}
}
}
}
else
{
lean_object* v___x_437_; 
lean_dec_ref_known(v_tail_391_, 2);
lean_dec_ref_known(v_tail_390_, 2);
lean_dec_ref_known(v_tail_389_, 2);
lean_dec_ref_known(v_tail_317_, 2);
v___x_437_ = lean_box(0);
return v___x_437_;
}
}
else
{
lean_object* v___x_438_; 
lean_dec_ref_known(v_tail_390_, 2);
lean_dec(v_tail_391_);
lean_dec_ref_known(v_tail_389_, 2);
lean_dec_ref_known(v_tail_317_, 2);
v___x_438_ = lean_box(0);
return v___x_438_;
}
}
else
{
lean_object* v___x_439_; 
lean_dec_ref_known(v_tail_389_, 2);
lean_dec(v_tail_390_);
lean_dec_ref_known(v_tail_317_, 2);
v___x_439_ = lean_box(0);
return v___x_439_;
}
}
else
{
lean_object* v___x_440_; 
lean_dec(v_tail_389_);
lean_dec_ref_known(v_tail_317_, 2);
v___x_440_ = lean_box(0);
return v___x_440_;
}
}
else
{
lean_object* v___x_441_; 
lean_dec(v_tail_317_);
v___x_441_ = lean_box(0);
return v___x_441_;
}
}
}
else
{
lean_object* v___x_442_; 
lean_dec(v___x_315_);
lean_dec(v_state_310_);
v___x_442_ = lean_box(0);
return v___x_442_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F1Audit_command___boxed(lean_object* v_state_443_, lean_object* v_line_444_){
_start:
{
lean_object* v_res_445_; 
v_res_445_ = lp_agiBlueprint_F1Audit_command(v_state_443_, v_line_444_);
lean_dec_ref(v_line_444_);
return v_res_445_;
}
}
static lean_object* _init_lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__1___boxed__const__1(void){
_start:
{
uint32_t v___x_447_; lean_object* v___x_448_; 
v___x_447_ = 2;
v___x_448_ = lean_box_uint32(v___x_447_);
return v___x_448_;
}
}
static lean_object* _init_lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__1(void){
_start:
{
lean_object* v___x_449_; lean_object* v___x_450_; 
v___x_449_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__1___boxed__const__1;
v___x_450_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_450_, 0, v___x_449_);
return v___x_450_;
}
}
static lean_object* _init_lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__2___boxed__const__1(void){
_start:
{
uint32_t v___x_451_; lean_object* v___x_452_; 
v___x_451_ = 0;
v___x_452_ = lean_box_uint32(v___x_451_);
return v___x_452_;
}
}
static lean_object* _init_lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__2(void){
_start:
{
lean_object* v___x_453_; lean_object* v___x_454_; 
v___x_453_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__2___boxed__const__1;
v___x_454_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_454_, 0, v___x_453_);
return v___x_454_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg(lean_object* v_val_455_, lean_object* v_val_456_, lean_object* v_a_457_){
_start:
{
lean_object* v_getLine_459_; lean_object* v___x_460_; 
v_getLine_459_ = lean_ctor_get(v_val_455_, 3);
lean_inc_ref(v_getLine_459_);
v___x_460_ = lean_apply_1(v_getLine_459_, lean_box(0));
if (lean_obj_tag(v___x_460_) == 0)
{
lean_object* v_a_461_; lean_object* v___x_463_; uint8_t v_isShared_464_; uint8_t v_isSharedCheck_539_; 
v_a_461_ = lean_ctor_get(v___x_460_, 0);
v_isSharedCheck_539_ = !lean_is_exclusive(v___x_460_);
if (v_isSharedCheck_539_ == 0)
{
v___x_463_ = v___x_460_;
v_isShared_464_ = v_isSharedCheck_539_;
goto v_resetjp_462_;
}
else
{
lean_inc(v_a_461_);
lean_dec(v___x_460_);
v___x_463_ = lean_box(0);
v_isShared_464_ = v_isSharedCheck_539_;
goto v_resetjp_462_;
}
v_resetjp_462_:
{
lean_object* v_snd_465_; lean_object* v___x_467_; uint8_t v_isShared_468_; uint8_t v_isSharedCheck_537_; 
v_snd_465_ = lean_ctor_get(v_a_457_, 1);
v_isSharedCheck_537_ = !lean_is_exclusive(v_a_457_);
if (v_isSharedCheck_537_ == 0)
{
lean_object* v_unused_538_; 
v_unused_538_ = lean_ctor_get(v_a_457_, 0);
lean_dec(v_unused_538_);
v___x_467_ = v_a_457_;
v_isShared_468_ = v_isSharedCheck_537_;
goto v_resetjp_466_;
}
else
{
lean_inc(v_snd_465_);
lean_dec(v_a_457_);
v___x_467_ = lean_box(0);
v_isShared_468_ = v_isSharedCheck_537_;
goto v_resetjp_466_;
}
v_resetjp_466_:
{
lean_object* v___x_469_; lean_object* v___x_470_; uint8_t v___x_471_; 
v___x_469_ = lean_string_utf8_byte_size(v_a_461_);
v___x_470_ = lean_unsigned_to_nat(0u);
v___x_471_ = lean_nat_dec_eq(v___x_469_, v___x_470_);
if (v___x_471_ == 0)
{
lean_object* v___x_472_; lean_object* v___x_473_; lean_object* v___x_474_; lean_object* v___x_475_; 
lean_del_object(v___x_463_);
v___x_472_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_472_, 0, v_a_461_);
lean_ctor_set(v___x_472_, 1, v___x_470_);
lean_ctor_set(v___x_472_, 2, v___x_469_);
v___x_473_ = l_String_Slice_trimAscii(v___x_472_);
v___x_474_ = l_String_Slice_toString(v___x_473_);
lean_dec_ref(v___x_473_);
lean_inc(v_snd_465_);
v___x_475_ = lp_agiBlueprint_F1Audit_command(v_snd_465_, v___x_474_);
lean_dec_ref(v___x_474_);
if (lean_obj_tag(v___x_475_) == 0)
{
lean_object* v___x_476_; lean_object* v___x_477_; lean_object* v___x_478_; 
lean_dec_ref(v_val_456_);
lean_dec_ref(v_val_455_);
v___x_476_ = lean_get_stderr();
v___x_477_ = ((lean_object*)(lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__0));
v___x_478_ = l_IO_FS_Stream_putStrLn(v___x_476_, v___x_477_);
if (lean_obj_tag(v___x_478_) == 0)
{
lean_object* v___x_480_; uint8_t v_isShared_481_; uint8_t v_isSharedCheck_489_; 
v_isSharedCheck_489_ = !lean_is_exclusive(v___x_478_);
if (v_isSharedCheck_489_ == 0)
{
lean_object* v_unused_490_; 
v_unused_490_ = lean_ctor_get(v___x_478_, 0);
lean_dec(v_unused_490_);
v___x_480_ = v___x_478_;
v_isShared_481_ = v_isSharedCheck_489_;
goto v_resetjp_479_;
}
else
{
lean_dec(v___x_478_);
v___x_480_ = lean_box(0);
v_isShared_481_ = v_isSharedCheck_489_;
goto v_resetjp_479_;
}
v_resetjp_479_:
{
lean_object* v___x_482_; lean_object* v___x_484_; 
v___x_482_ = lean_obj_once(&lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__1, &lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__1_once, _init_lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__1);
if (v_isShared_468_ == 0)
{
lean_ctor_set(v___x_467_, 0, v___x_482_);
v___x_484_ = v___x_467_;
goto v_reusejp_483_;
}
else
{
lean_object* v_reuseFailAlloc_488_; 
v_reuseFailAlloc_488_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_488_, 0, v___x_482_);
lean_ctor_set(v_reuseFailAlloc_488_, 1, v_snd_465_);
v___x_484_ = v_reuseFailAlloc_488_;
goto v_reusejp_483_;
}
v_reusejp_483_:
{
lean_object* v___x_486_; 
if (v_isShared_481_ == 0)
{
lean_ctor_set(v___x_480_, 0, v___x_484_);
v___x_486_ = v___x_480_;
goto v_reusejp_485_;
}
else
{
lean_object* v_reuseFailAlloc_487_; 
v_reuseFailAlloc_487_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_487_, 0, v___x_484_);
v___x_486_ = v_reuseFailAlloc_487_;
goto v_reusejp_485_;
}
v_reusejp_485_:
{
return v___x_486_;
}
}
}
}
else
{
lean_object* v_a_491_; lean_object* v___x_493_; uint8_t v_isShared_494_; uint8_t v_isSharedCheck_498_; 
lean_del_object(v___x_467_);
lean_dec(v_snd_465_);
v_a_491_ = lean_ctor_get(v___x_478_, 0);
v_isSharedCheck_498_ = !lean_is_exclusive(v___x_478_);
if (v_isSharedCheck_498_ == 0)
{
v___x_493_ = v___x_478_;
v_isShared_494_ = v_isSharedCheck_498_;
goto v_resetjp_492_;
}
else
{
lean_inc(v_a_491_);
lean_dec(v___x_478_);
v___x_493_ = lean_box(0);
v_isShared_494_ = v_isSharedCheck_498_;
goto v_resetjp_492_;
}
v_resetjp_492_:
{
lean_object* v___x_496_; 
if (v_isShared_494_ == 0)
{
v___x_496_ = v___x_493_;
goto v_reusejp_495_;
}
else
{
lean_object* v_reuseFailAlloc_497_; 
v_reuseFailAlloc_497_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_497_, 0, v_a_491_);
v___x_496_ = v_reuseFailAlloc_497_;
goto v_reusejp_495_;
}
v_reusejp_495_:
{
return v___x_496_;
}
}
}
}
else
{
lean_object* v_val_499_; lean_object* v_fst_500_; lean_object* v_snd_501_; lean_object* v___x_503_; uint8_t v_isShared_504_; uint8_t v_isSharedCheck_529_; 
lean_del_object(v___x_467_);
lean_dec(v_snd_465_);
v_val_499_ = lean_ctor_get(v___x_475_, 0);
lean_inc(v_val_499_);
lean_dec_ref_known(v___x_475_, 1);
v_fst_500_ = lean_ctor_get(v_val_499_, 0);
v_snd_501_ = lean_ctor_get(v_val_499_, 1);
v_isSharedCheck_529_ = !lean_is_exclusive(v_val_499_);
if (v_isSharedCheck_529_ == 0)
{
v___x_503_ = v_val_499_;
v_isShared_504_ = v_isSharedCheck_529_;
goto v_resetjp_502_;
}
else
{
lean_inc(v_snd_501_);
lean_inc(v_fst_500_);
lean_dec(v_val_499_);
v___x_503_ = lean_box(0);
v_isShared_504_ = v_isSharedCheck_529_;
goto v_resetjp_502_;
}
v_resetjp_502_:
{
lean_object* v___x_505_; 
lean_inc_ref(v_val_456_);
v___x_505_ = l_IO_FS_Stream_putStrLn(v_val_456_, v_snd_501_);
if (lean_obj_tag(v___x_505_) == 0)
{
lean_object* v_flush_506_; lean_object* v___x_507_; 
lean_dec_ref_known(v___x_505_, 1);
v_flush_506_ = lean_ctor_get(v_val_456_, 0);
lean_inc_ref(v_flush_506_);
v___x_507_ = lean_apply_1(v_flush_506_, lean_box(0));
if (lean_obj_tag(v___x_507_) == 0)
{
lean_object* v___x_508_; lean_object* v___x_510_; 
lean_dec_ref_known(v___x_507_, 1);
v___x_508_ = lean_box(0);
if (v_isShared_504_ == 0)
{
lean_ctor_set(v___x_503_, 1, v_fst_500_);
lean_ctor_set(v___x_503_, 0, v___x_508_);
v___x_510_ = v___x_503_;
goto v_reusejp_509_;
}
else
{
lean_object* v_reuseFailAlloc_512_; 
v_reuseFailAlloc_512_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_512_, 0, v___x_508_);
lean_ctor_set(v_reuseFailAlloc_512_, 1, v_fst_500_);
v___x_510_ = v_reuseFailAlloc_512_;
goto v_reusejp_509_;
}
v_reusejp_509_:
{
v_a_457_ = v___x_510_;
goto _start;
}
}
else
{
lean_object* v_a_513_; lean_object* v___x_515_; uint8_t v_isShared_516_; uint8_t v_isSharedCheck_520_; 
lean_del_object(v___x_503_);
lean_dec(v_fst_500_);
lean_dec_ref(v_val_456_);
lean_dec_ref(v_val_455_);
v_a_513_ = lean_ctor_get(v___x_507_, 0);
v_isSharedCheck_520_ = !lean_is_exclusive(v___x_507_);
if (v_isSharedCheck_520_ == 0)
{
v___x_515_ = v___x_507_;
v_isShared_516_ = v_isSharedCheck_520_;
goto v_resetjp_514_;
}
else
{
lean_inc(v_a_513_);
lean_dec(v___x_507_);
v___x_515_ = lean_box(0);
v_isShared_516_ = v_isSharedCheck_520_;
goto v_resetjp_514_;
}
v_resetjp_514_:
{
lean_object* v___x_518_; 
if (v_isShared_516_ == 0)
{
v___x_518_ = v___x_515_;
goto v_reusejp_517_;
}
else
{
lean_object* v_reuseFailAlloc_519_; 
v_reuseFailAlloc_519_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_519_, 0, v_a_513_);
v___x_518_ = v_reuseFailAlloc_519_;
goto v_reusejp_517_;
}
v_reusejp_517_:
{
return v___x_518_;
}
}
}
}
else
{
lean_object* v_a_521_; lean_object* v___x_523_; uint8_t v_isShared_524_; uint8_t v_isSharedCheck_528_; 
lean_del_object(v___x_503_);
lean_dec(v_fst_500_);
lean_dec_ref(v_val_456_);
lean_dec_ref(v_val_455_);
v_a_521_ = lean_ctor_get(v___x_505_, 0);
v_isSharedCheck_528_ = !lean_is_exclusive(v___x_505_);
if (v_isSharedCheck_528_ == 0)
{
v___x_523_ = v___x_505_;
v_isShared_524_ = v_isSharedCheck_528_;
goto v_resetjp_522_;
}
else
{
lean_inc(v_a_521_);
lean_dec(v___x_505_);
v___x_523_ = lean_box(0);
v_isShared_524_ = v_isSharedCheck_528_;
goto v_resetjp_522_;
}
v_resetjp_522_:
{
lean_object* v___x_526_; 
if (v_isShared_524_ == 0)
{
v___x_526_ = v___x_523_;
goto v_reusejp_525_;
}
else
{
lean_object* v_reuseFailAlloc_527_; 
v_reuseFailAlloc_527_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_527_, 0, v_a_521_);
v___x_526_ = v_reuseFailAlloc_527_;
goto v_reusejp_525_;
}
v_reusejp_525_:
{
return v___x_526_;
}
}
}
}
}
}
else
{
lean_object* v___x_530_; lean_object* v___x_532_; 
lean_dec(v_a_461_);
lean_dec_ref(v_val_456_);
lean_dec_ref(v_val_455_);
v___x_530_ = lean_obj_once(&lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__2, &lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__2_once, _init_lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__2);
if (v_isShared_468_ == 0)
{
lean_ctor_set(v___x_467_, 0, v___x_530_);
v___x_532_ = v___x_467_;
goto v_reusejp_531_;
}
else
{
lean_object* v_reuseFailAlloc_536_; 
v_reuseFailAlloc_536_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_536_, 0, v___x_530_);
lean_ctor_set(v_reuseFailAlloc_536_, 1, v_snd_465_);
v___x_532_ = v_reuseFailAlloc_536_;
goto v_reusejp_531_;
}
v_reusejp_531_:
{
lean_object* v___x_534_; 
if (v_isShared_464_ == 0)
{
lean_ctor_set(v___x_463_, 0, v___x_532_);
v___x_534_ = v___x_463_;
goto v_reusejp_533_;
}
else
{
lean_object* v_reuseFailAlloc_535_; 
v_reuseFailAlloc_535_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_535_, 0, v___x_532_);
v___x_534_ = v_reuseFailAlloc_535_;
goto v_reusejp_533_;
}
v_reusejp_533_:
{
return v___x_534_;
}
}
}
}
}
}
else
{
lean_object* v_a_540_; lean_object* v___x_542_; uint8_t v_isShared_543_; uint8_t v_isSharedCheck_547_; 
lean_dec_ref(v_a_457_);
lean_dec_ref(v_val_456_);
lean_dec_ref(v_val_455_);
v_a_540_ = lean_ctor_get(v___x_460_, 0);
v_isSharedCheck_547_ = !lean_is_exclusive(v___x_460_);
if (v_isSharedCheck_547_ == 0)
{
v___x_542_ = v___x_460_;
v_isShared_543_ = v_isSharedCheck_547_;
goto v_resetjp_541_;
}
else
{
lean_inc(v_a_540_);
lean_dec(v___x_460_);
v___x_542_ = lean_box(0);
v_isShared_543_ = v_isSharedCheck_547_;
goto v_resetjp_541_;
}
v_resetjp_541_:
{
lean_object* v___x_545_; 
if (v_isShared_543_ == 0)
{
v___x_545_ = v___x_542_;
goto v_reusejp_544_;
}
else
{
lean_object* v_reuseFailAlloc_546_; 
v_reuseFailAlloc_546_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_546_, 0, v_a_540_);
v___x_545_ = v_reuseFailAlloc_546_;
goto v_reusejp_544_;
}
v_reusejp_544_:
{
return v___x_545_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___boxed(lean_object* v_val_548_, lean_object* v_val_549_, lean_object* v_a_550_, lean_object* v___y_551_){
_start:
{
lean_object* v_res_552_; 
v_res_552_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg(v_val_548_, v_val_549_, v_a_550_);
return v_res_552_;
}
}
LEAN_EXPORT lean_object* _lean_main(){
_start:
{
lean_object* v___x_556_; lean_object* v___x_557_; lean_object* v___x_558_; lean_object* v___x_559_; 
v___x_556_ = lean_get_stdin();
v___x_557_ = lean_get_stdout();
v___x_558_ = ((lean_object*)(lp_agiBlueprint_main___closed__0));
v___x_559_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg(v___x_556_, v___x_557_, v___x_558_);
if (lean_obj_tag(v___x_559_) == 0)
{
lean_object* v_a_560_; lean_object* v___x_562_; uint8_t v_isShared_563_; uint8_t v_isSharedCheck_573_; 
v_a_560_ = lean_ctor_get(v___x_559_, 0);
v_isSharedCheck_573_ = !lean_is_exclusive(v___x_559_);
if (v_isSharedCheck_573_ == 0)
{
v___x_562_ = v___x_559_;
v_isShared_563_ = v_isSharedCheck_573_;
goto v_resetjp_561_;
}
else
{
lean_inc(v_a_560_);
lean_dec(v___x_559_);
v___x_562_ = lean_box(0);
v_isShared_563_ = v_isSharedCheck_573_;
goto v_resetjp_561_;
}
v_resetjp_561_:
{
lean_object* v_fst_564_; 
v_fst_564_ = lean_ctor_get(v_a_560_, 0);
lean_inc(v_fst_564_);
lean_dec(v_a_560_);
if (lean_obj_tag(v_fst_564_) == 0)
{
lean_object* v___x_565_; lean_object* v___x_567_; 
v___x_565_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__2___boxed__const__1;
if (v_isShared_563_ == 0)
{
lean_ctor_set(v___x_562_, 0, v___x_565_);
v___x_567_ = v___x_562_;
goto v_reusejp_566_;
}
else
{
lean_object* v_reuseFailAlloc_568_; 
v_reuseFailAlloc_568_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_568_, 0, v___x_565_);
v___x_567_ = v_reuseFailAlloc_568_;
goto v_reusejp_566_;
}
v_reusejp_566_:
{
return v___x_567_;
}
}
else
{
lean_object* v_val_569_; lean_object* v___x_571_; 
v_val_569_ = lean_ctor_get(v_fst_564_, 0);
lean_inc(v_val_569_);
lean_dec_ref_known(v_fst_564_, 1);
if (v_isShared_563_ == 0)
{
lean_ctor_set(v___x_562_, 0, v_val_569_);
v___x_571_ = v___x_562_;
goto v_reusejp_570_;
}
else
{
lean_object* v_reuseFailAlloc_572_; 
v_reuseFailAlloc_572_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_572_, 0, v_val_569_);
v___x_571_ = v_reuseFailAlloc_572_;
goto v_reusejp_570_;
}
v_reusejp_570_:
{
return v___x_571_;
}
}
}
}
else
{
lean_object* v_a_574_; lean_object* v___x_576_; uint8_t v_isShared_577_; uint8_t v_isSharedCheck_581_; 
v_a_574_ = lean_ctor_get(v___x_559_, 0);
v_isSharedCheck_581_ = !lean_is_exclusive(v___x_559_);
if (v_isSharedCheck_581_ == 0)
{
v___x_576_ = v___x_559_;
v_isShared_577_ = v_isSharedCheck_581_;
goto v_resetjp_575_;
}
else
{
lean_inc(v_a_574_);
lean_dec(v___x_559_);
v___x_576_ = lean_box(0);
v_isShared_577_ = v_isSharedCheck_581_;
goto v_resetjp_575_;
}
v_resetjp_575_:
{
lean_object* v___x_579_; 
if (v_isShared_577_ == 0)
{
v___x_579_ = v___x_576_;
goto v_reusejp_578_;
}
else
{
lean_object* v_reuseFailAlloc_580_; 
v_reuseFailAlloc_580_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_580_, 0, v_a_574_);
v___x_579_ = v_reuseFailAlloc_580_;
goto v_reusejp_578_;
}
v_reusejp_578_:
{
return v___x_579_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_main___boxed(lean_object* v_a_582_){
_start:
{
lean_object* v_res_583_; 
v_res_583_ = _lean_main();
return v_res_583_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0(lean_object* v_val_584_, lean_object* v_val_585_, lean_object* v_inst_586_, lean_object* v_a_587_){
_start:
{
lean_object* v___x_589_; 
v___x_589_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg(v_val_584_, v_val_585_, v_a_587_);
return v___x_589_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___boxed(lean_object* v_val_590_, lean_object* v_val_591_, lean_object* v_inst_592_, lean_object* v_a_593_, lean_object* v___y_594_){
_start:
{
lean_object* v_res_595_; 
v_res_595_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0(v_val_590_, v_val_591_, v_inst_592_, v_a_593_);
return v_res_595_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_Target(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F1AuditMain(uint8_t builtin) {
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
res = initialize_agiBlueprint_Target(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__1___boxed__const__1 = _init_lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__1___boxed__const__1();
lean_mark_persistent(lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__1___boxed__const__1);
lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__2___boxed__const__1 = _init_lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__2___boxed__const__1();
lean_mark_persistent(lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___closed__2___boxed__const__1);
return lean_io_result_mk_ok(lean_box(0));
}
char ** lean_setup_args(int argc, char ** argv);
#if defined(WIN32) || defined(_WIN32)
#include <windows.h>
#endif
lean_object* run_main(int argc, char ** argv) {
    return _lean_main();
}
int main(int argc, char ** argv) {
#if defined(WIN32) || defined(_WIN32)
  SetErrorMode(SEM_FAILCRITICALERRORS);
  SetConsoleOutputCP(CP_UTF8);
#endif
  lean_object* res;
  argv = lean_setup_args(argc, argv);
  res = initialize_agiBlueprint_F1AuditMain(1 /* builtin */);
  lean_io_mark_end_initialization();
  if (lean_io_result_is_ok(res)) {
    lean_dec_ref(res);
    lean_init_task_manager();
    res = lean_run_main(&run_main, argc, argv);
  }
  lean_finalize_task_manager();
  if (lean_io_result_is_ok(res)) {
    int ret = lean_unbox_uint32(lean_io_result_get_value(res));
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
