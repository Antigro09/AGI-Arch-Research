// Lean compiler output
// Module: F1Stream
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
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* l_List_range(lean_object*);
lean_object* lp_agiBlueprint_List_filterTR_loop___at___00FullFrontier_reportSlots_spec__0(lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_List_mapTR_loop___at___00FullFrontier_inferredBit_spec__0(lean_object*, lean_object*, lean_object*);
lean_object* l_List_reverse___redArg(lean_object*);
lean_object* l___private_Init_Data_List_Impl_0__List_takeTR_go___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_List_lengthTR___redArg(lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
uint8_t lp_agiBlueprint_FullFrontier_majority(lean_object*);
static const lean_array_object lp_agiBlueprint___private_F1Stream_0__FullFrontier_recent___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_agiBlueprint___private_F1Stream_0__FullFrontier_recent___redArg___closed__0 = (const lean_object*)&lp_agiBlueprint___private_F1Stream_0__FullFrontier_recent___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Stream_0__FullFrontier_recent___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Stream_0__FullFrontier_recent(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Stream_0__FullFrontier_canonical(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Stream_0__FullFrontier_elapsed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Stream_0__FullFrontier_elapsed___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Stream_0__FullFrontier_adapterStep_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Stream_0__FullFrontier_adapterStep_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Stream_0__FullFrontier_recent___redArg(lean_object* v_width_3_, lean_object* v_xs_4_){
_start:
{
lean_object* v___x_5_; lean_object* v___x_6_; lean_object* v___x_7_; lean_object* v___x_8_; 
v___x_5_ = l_List_reverse___redArg(v_xs_4_);
v___x_6_ = ((lean_object*)(lp_agiBlueprint___private_F1Stream_0__FullFrontier_recent___redArg___closed__0));
lean_inc(v___x_5_);
v___x_7_ = l___private_Init_Data_List_Impl_0__List_takeTR_go___redArg(v___x_5_, v___x_5_, v_width_3_, v___x_6_);
lean_dec(v___x_5_);
v___x_8_ = l_List_reverse___redArg(v___x_7_);
return v___x_8_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Stream_0__FullFrontier_recent(lean_object* v_00_u03b1_9_, lean_object* v_width_10_, lean_object* v_xs_11_){
_start:
{
lean_object* v___x_12_; 
v___x_12_ = lp_agiBlueprint___private_F1Stream_0__FullFrontier_recent___redArg(v_width_10_, v_xs_11_);
return v___x_12_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Stream_0__FullFrontier_canonical(lean_object* v_width_13_, lean_object* v_xs_14_){
_start:
{
lean_object* v_votes_15_; lean_object* v___x_16_; uint8_t v___x_17_; 
lean_inc(v_width_13_);
v_votes_15_ = lp_agiBlueprint___private_F1Stream_0__FullFrontier_recent___redArg(v_width_13_, v_xs_14_);
v___x_16_ = l_List_lengthTR___redArg(v_votes_15_);
v___x_17_ = lean_nat_dec_eq(v___x_16_, v_width_13_);
lean_dec(v_width_13_);
lean_dec(v___x_16_);
if (v___x_17_ == 0)
{
lean_object* v___x_18_; 
v___x_18_ = lean_alloc_ctor(0, 1, 1);
lean_ctor_set(v___x_18_, 0, v_votes_15_);
lean_ctor_set_uint8(v___x_18_, sizeof(void*)*1, v___x_17_);
return v___x_18_;
}
else
{
uint8_t v___x_19_; lean_object* v___x_20_; 
lean_inc(v_votes_15_);
v___x_19_ = lp_agiBlueprint_FullFrontier_majority(v_votes_15_);
v___x_20_ = lean_alloc_ctor(0, 1, 1);
lean_ctor_set(v___x_20_, 0, v_votes_15_);
lean_ctor_set_uint8(v___x_20_, sizeof(void*)*1, v___x_19_);
return v___x_20_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Stream_0__FullFrontier_elapsed(lean_object* v_stride_21_, lean_object* v_delay_22_, lean_object* v_t_23_, lean_object* v_report_24_){
_start:
{
lean_object* v___x_25_; lean_object* v___x_26_; lean_object* v___x_27_; lean_object* v___x_28_; lean_object* v___x_29_; 
v___x_25_ = lean_nat_sub(v_t_23_, v_delay_22_);
v___x_26_ = l_List_range(v___x_25_);
v___x_27_ = lean_box(0);
v___x_28_ = lp_agiBlueprint_List_filterTR_loop___at___00FullFrontier_reportSlots_spec__0(v_stride_21_, v___x_26_, v___x_27_);
v___x_29_ = lp_agiBlueprint_List_mapTR_loop___at___00FullFrontier_inferredBit_spec__0(v_report_24_, v___x_28_, v___x_27_);
return v___x_29_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Stream_0__FullFrontier_elapsed___boxed(lean_object* v_stride_30_, lean_object* v_delay_31_, lean_object* v_t_32_, lean_object* v_report_33_){
_start:
{
lean_object* v_res_34_; 
v_res_34_ = lp_agiBlueprint___private_F1Stream_0__FullFrontier_elapsed(v_stride_30_, v_delay_31_, v_t_32_, v_report_33_);
lean_dec(v_t_32_);
lean_dec(v_delay_31_);
lean_dec(v_stride_30_);
return v_res_34_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Stream_0__FullFrontier_adapterStep_match__1_splitter___redArg(lean_object* v_arrived_35_, lean_object* v_h__1_36_, lean_object* v_h__2_37_){
_start:
{
if (lean_obj_tag(v_arrived_35_) == 0)
{
lean_object* v___x_38_; lean_object* v___x_39_; 
lean_dec(v_h__2_37_);
v___x_38_ = lean_box(0);
v___x_39_ = lean_apply_1(v_h__1_36_, v___x_38_);
return v___x_39_;
}
else
{
lean_object* v_val_40_; lean_object* v___x_41_; 
lean_dec(v_h__1_36_);
v_val_40_ = lean_ctor_get(v_arrived_35_, 0);
lean_inc(v_val_40_);
lean_dec_ref_known(v_arrived_35_, 1);
v___x_41_ = lean_apply_1(v_h__2_37_, v_val_40_);
return v___x_41_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Stream_0__FullFrontier_adapterStep_match__1_splitter(lean_object* v_motive_42_, lean_object* v_arrived_43_, lean_object* v_h__1_44_, lean_object* v_h__2_45_){
_start:
{
if (lean_obj_tag(v_arrived_43_) == 0)
{
lean_object* v___x_46_; lean_object* v___x_47_; 
lean_dec(v_h__2_45_);
v___x_46_ = lean_box(0);
v___x_47_ = lean_apply_1(v_h__1_44_, v___x_46_);
return v___x_47_;
}
else
{
lean_object* v_val_48_; lean_object* v___x_49_; 
lean_dec(v_h__1_44_);
v_val_48_ = lean_ctor_get(v_arrived_43_, 0);
lean_inc(v_val_48_);
lean_dec_ref_known(v_arrived_43_, 1);
v___x_49_ = lean_apply_1(v_h__2_45_, v_val_48_);
return v___x_49_;
}
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_Target(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F1Stream(uint8_t builtin) {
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
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
