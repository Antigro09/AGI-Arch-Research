// Lean compiler output
// Module: F2Lower
// Imports: public import Init public meta import Init public import F2WordCode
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
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Lower_0__FullFrontier_runRetry_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Lower_0__FullFrontier_runRetry_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Lower_0__FullFrontier_runRetry_match__1_splitter___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Lower_0__FullFrontier_runRetry_match__1_splitter___redArg(lean_object* v_x_1_, lean_object* v_x_2_, lean_object* v_h__1_3_, lean_object* v_h__2_4_, lean_object* v_h__3_5_){
_start:
{
if (lean_obj_tag(v_x_2_) == 0)
{
uint8_t v_a_6_; lean_object* v___x_7_; lean_object* v___x_8_; 
lean_dec(v_h__3_5_);
lean_dec(v_h__2_4_);
v_a_6_ = lean_ctor_get_uint8(v_x_2_, 0);
lean_dec_ref_known(v_x_2_, 0);
v___x_7_ = lean_box(v_a_6_);
v___x_8_ = lean_apply_2(v_h__1_3_, v_x_1_, v___x_7_);
return v___x_8_;
}
else
{
lean_dec(v_h__1_3_);
if (lean_obj_tag(v_x_1_) == 0)
{
lean_object* v_a_9_; lean_object* v___x_10_; 
lean_dec(v_h__3_5_);
v_a_9_ = lean_ctor_get(v_x_2_, 0);
lean_inc_ref(v_a_9_);
lean_dec_ref_known(v_x_2_, 1);
v___x_10_ = lean_apply_1(v_h__2_4_, v_a_9_);
return v___x_10_;
}
else
{
lean_object* v_a_11_; lean_object* v_head_12_; lean_object* v_tail_13_; lean_object* v___x_14_; 
lean_dec(v_h__2_4_);
v_a_11_ = lean_ctor_get(v_x_2_, 0);
lean_inc_ref(v_a_11_);
lean_dec_ref_known(v_x_2_, 1);
v_head_12_ = lean_ctor_get(v_x_1_, 0);
lean_inc(v_head_12_);
v_tail_13_ = lean_ctor_get(v_x_1_, 1);
lean_inc(v_tail_13_);
lean_dec_ref_known(v_x_1_, 2);
v___x_14_ = lean_apply_3(v_h__3_5_, v_head_12_, v_tail_13_, v_a_11_);
return v___x_14_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Lower_0__FullFrontier_runRetry_match__1_splitter(lean_object* v_n_15_, lean_object* v_motive_16_, lean_object* v_x_17_, lean_object* v_x_18_, lean_object* v_h__1_19_, lean_object* v_h__2_20_, lean_object* v_h__3_21_){
_start:
{
if (lean_obj_tag(v_x_18_) == 0)
{
uint8_t v_a_22_; lean_object* v___x_23_; lean_object* v___x_24_; 
lean_dec(v_h__3_21_);
lean_dec(v_h__2_20_);
v_a_22_ = lean_ctor_get_uint8(v_x_18_, 0);
lean_dec_ref_known(v_x_18_, 0);
v___x_23_ = lean_box(v_a_22_);
v___x_24_ = lean_apply_2(v_h__1_19_, v_x_17_, v___x_23_);
return v___x_24_;
}
else
{
lean_dec(v_h__1_19_);
if (lean_obj_tag(v_x_17_) == 0)
{
lean_object* v_a_25_; lean_object* v___x_26_; 
lean_dec(v_h__3_21_);
v_a_25_ = lean_ctor_get(v_x_18_, 0);
lean_inc_ref(v_a_25_);
lean_dec_ref_known(v_x_18_, 1);
v___x_26_ = lean_apply_1(v_h__2_20_, v_a_25_);
return v___x_26_;
}
else
{
lean_object* v_a_27_; lean_object* v_head_28_; lean_object* v_tail_29_; lean_object* v___x_30_; 
lean_dec(v_h__2_20_);
v_a_27_ = lean_ctor_get(v_x_18_, 0);
lean_inc_ref(v_a_27_);
lean_dec_ref_known(v_x_18_, 1);
v_head_28_ = lean_ctor_get(v_x_17_, 0);
lean_inc(v_head_28_);
v_tail_29_ = lean_ctor_get(v_x_17_, 1);
lean_inc(v_tail_29_);
lean_dec_ref_known(v_x_17_, 2);
v___x_30_ = lean_apply_3(v_h__3_21_, v_head_28_, v_tail_29_, v_a_27_);
return v___x_30_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Lower_0__FullFrontier_runRetry_match__1_splitter___boxed(lean_object* v_n_31_, lean_object* v_motive_32_, lean_object* v_x_33_, lean_object* v_x_34_, lean_object* v_h__1_35_, lean_object* v_h__2_36_, lean_object* v_h__3_37_){
_start:
{
lean_object* v_res_38_; 
v_res_38_ = lp_agiBlueprint___private_F2Lower_0__FullFrontier_runRetry_match__1_splitter(v_n_31_, v_motive_32_, v_x_33_, v_x_34_, v_h__1_35_, v_h__2_36_, v_h__3_37_);
lean_dec(v_n_31_);
return v_res_38_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_F2WordCode(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F2Lower(uint8_t builtin) {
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
res = initialize_agiBlueprint_F2WordCode(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
