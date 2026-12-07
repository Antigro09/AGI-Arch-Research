// Lean compiler output
// Module: F2WordCode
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
lean_object* l_List_ofFn___redArg(lean_object*, lean_object*);
lean_object* l_BitVec_ofBoolListLE(lean_object*);
uint8_t l_Nat_testBit(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_packWord(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_unpackWord___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_unpackWord___redArg___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_unpackWord(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_unpackWord___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_packWord(lean_object* v_n_1_, lean_object* v_w_2_){
_start:
{
lean_object* v___x_3_; lean_object* v___x_4_; 
v___x_3_ = l_List_ofFn___redArg(v_n_1_, v_w_2_);
v___x_4_ = l_BitVec_ofBoolListLE(v___x_3_);
lean_dec(v___x_3_);
return v___x_4_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_unpackWord___redArg(lean_object* v_c_5_, lean_object* v_i_6_){
_start:
{
uint8_t v___x_7_; 
v___x_7_ = l_Nat_testBit(v_c_5_, v_i_6_);
return v___x_7_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_unpackWord___redArg___boxed(lean_object* v_c_8_, lean_object* v_i_9_){
_start:
{
uint8_t v_res_10_; lean_object* v_r_11_; 
v_res_10_ = lp_agiBlueprint_FullFrontier_unpackWord___redArg(v_c_8_, v_i_9_);
lean_dec(v_i_9_);
lean_dec(v_c_8_);
v_r_11_ = lean_box(v_res_10_);
return v_r_11_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_unpackWord(lean_object* v_n_12_, lean_object* v_c_13_, lean_object* v_i_14_){
_start:
{
uint8_t v___x_15_; 
v___x_15_ = l_Nat_testBit(v_c_13_, v_i_14_);
return v___x_15_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_unpackWord___boxed(lean_object* v_n_16_, lean_object* v_c_17_, lean_object* v_i_18_){
_start:
{
uint8_t v_res_19_; lean_object* v_r_20_; 
v_res_19_ = lp_agiBlueprint_FullFrontier_unpackWord(v_n_16_, v_c_17_, v_i_18_);
lean_dec(v_i_18_);
lean_dec(v_c_17_);
lean_dec(v_n_16_);
v_r_20_ = lean_box(v_res_19_);
return v_r_20_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_Target(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F2WordCode(uint8_t builtin) {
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
