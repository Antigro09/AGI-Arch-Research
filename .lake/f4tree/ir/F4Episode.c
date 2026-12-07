// Lean compiler output
// Module: F4Episode
// Imports: public import Init public meta import Init public import F4Step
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
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Episode_0__F4Grounding_runEpisode_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Episode_0__F4Grounding_runEpisode_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Episode_0__F4Grounding_runEpisode_match__1_splitter___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Episode_0__F4Grounding_runEpisode_match__1_splitter___redArg(lean_object* v_x_1_, lean_object* v_x_2_, lean_object* v_h__1_3_, lean_object* v_h__2_4_){
_start:
{
if (lean_obj_tag(v_x_2_) == 0)
{
lean_object* v___x_5_; 
lean_dec(v_h__2_4_);
v___x_5_ = lean_apply_1(v_h__1_3_, v_x_1_);
return v___x_5_;
}
else
{
lean_object* v_head_6_; lean_object* v_snd_7_; lean_object* v_tail_8_; lean_object* v_fst_9_; lean_object* v_fst_10_; lean_object* v_snd_11_; lean_object* v___x_12_; 
lean_dec(v_h__1_3_);
v_head_6_ = lean_ctor_get(v_x_2_, 0);
lean_inc(v_head_6_);
v_snd_7_ = lean_ctor_get(v_head_6_, 1);
lean_inc(v_snd_7_);
v_tail_8_ = lean_ctor_get(v_x_2_, 1);
lean_inc(v_tail_8_);
lean_dec_ref_known(v_x_2_, 2);
v_fst_9_ = lean_ctor_get(v_head_6_, 0);
lean_inc(v_fst_9_);
lean_dec(v_head_6_);
v_fst_10_ = lean_ctor_get(v_snd_7_, 0);
lean_inc(v_fst_10_);
v_snd_11_ = lean_ctor_get(v_snd_7_, 1);
lean_inc(v_snd_11_);
lean_dec(v_snd_7_);
v___x_12_ = lean_apply_5(v_h__2_4_, v_x_1_, v_fst_9_, v_fst_10_, v_snd_11_, v_tail_8_);
return v___x_12_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Episode_0__F4Grounding_runEpisode_match__1_splitter(lean_object* v_W_13_, lean_object* v_A_14_, lean_object* v_S_15_, lean_object* v_G_16_, lean_object* v_m_17_, lean_object* v_motive_18_, lean_object* v_x_19_, lean_object* v_x_20_, lean_object* v_h__1_21_, lean_object* v_h__2_22_){
_start:
{
if (lean_obj_tag(v_x_20_) == 0)
{
lean_object* v___x_23_; 
lean_dec(v_h__2_22_);
v___x_23_ = lean_apply_1(v_h__1_21_, v_x_19_);
return v___x_23_;
}
else
{
lean_object* v_head_24_; lean_object* v_snd_25_; lean_object* v_tail_26_; lean_object* v_fst_27_; lean_object* v_fst_28_; lean_object* v_snd_29_; lean_object* v___x_30_; 
lean_dec(v_h__1_21_);
v_head_24_ = lean_ctor_get(v_x_20_, 0);
lean_inc(v_head_24_);
v_snd_25_ = lean_ctor_get(v_head_24_, 1);
lean_inc(v_snd_25_);
v_tail_26_ = lean_ctor_get(v_x_20_, 1);
lean_inc(v_tail_26_);
lean_dec_ref_known(v_x_20_, 2);
v_fst_27_ = lean_ctor_get(v_head_24_, 0);
lean_inc(v_fst_27_);
lean_dec(v_head_24_);
v_fst_28_ = lean_ctor_get(v_snd_25_, 0);
lean_inc(v_fst_28_);
v_snd_29_ = lean_ctor_get(v_snd_25_, 1);
lean_inc(v_snd_29_);
lean_dec(v_snd_25_);
v___x_30_ = lean_apply_5(v_h__2_22_, v_x_19_, v_fst_27_, v_fst_28_, v_snd_29_, v_tail_26_);
return v___x_30_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Episode_0__F4Grounding_runEpisode_match__1_splitter___boxed(lean_object* v_W_31_, lean_object* v_A_32_, lean_object* v_S_33_, lean_object* v_G_34_, lean_object* v_m_35_, lean_object* v_motive_36_, lean_object* v_x_37_, lean_object* v_x_38_, lean_object* v_h__1_39_, lean_object* v_h__2_40_){
_start:
{
lean_object* v_res_41_; 
v_res_41_ = lp_agiBlueprint___private_F4Episode_0__F4Grounding_runEpisode_match__1_splitter(v_W_31_, v_A_32_, v_S_33_, v_G_34_, v_m_35_, v_motive_36_, v_x_37_, v_x_38_, v_h__1_39_, v_h__2_40_);
lean_dec_ref(v_m_35_);
return v_res_41_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_F4Step(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F4Episode(uint8_t builtin) {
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
res = initialize_agiBlueprint_F4Step(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
