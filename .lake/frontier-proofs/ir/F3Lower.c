// Lean compiler output
// Module: F3Lower
// Imports: public import Init public meta import Init public import F3TreeLower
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
lean_object* l_Fin_cases___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint___private_F3Lower_0__FullFrontier_flipped___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3Lower_0__FullFrontier_flipped___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint___private_F3Lower_0__FullFrontier_flipped(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3Lower_0__FullFrontier_flipped___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint___private_F3Lower_0__FullFrontier_sparseFamily(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3Lower_0__FullFrontier_sparseFamily___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint___private_F3Lower_0__FullFrontier_flipped___redArg(lean_object* v_old_1_, lean_object* v_change_2_, lean_object* v_i_3_){
_start:
{
uint8_t v___x_4_; 
v___x_4_ = lean_nat_dec_eq(v_i_3_, v_change_2_);
if (v___x_4_ == 0)
{
lean_object* v___x_5_; uint8_t v___x_6_; 
v___x_5_ = lean_apply_1(v_old_1_, v_i_3_);
v___x_6_ = lean_unbox(v___x_5_);
return v___x_6_;
}
else
{
lean_object* v___x_7_; uint8_t v___x_8_; 
v___x_7_ = lean_apply_1(v_old_1_, v_i_3_);
v___x_8_ = lean_unbox(v___x_7_);
if (v___x_8_ == 0)
{
return v___x_4_;
}
else
{
uint8_t v___x_9_; 
v___x_9_ = 0;
return v___x_9_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3Lower_0__FullFrontier_flipped___redArg___boxed(lean_object* v_old_10_, lean_object* v_change_11_, lean_object* v_i_12_){
_start:
{
uint8_t v_res_13_; lean_object* v_r_14_; 
v_res_13_ = lp_agiBlueprint___private_F3Lower_0__FullFrontier_flipped___redArg(v_old_10_, v_change_11_, v_i_12_);
lean_dec(v_change_11_);
v_r_14_ = lean_box(v_res_13_);
return v_r_14_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint___private_F3Lower_0__FullFrontier_flipped(lean_object* v_k_15_, lean_object* v_old_16_, lean_object* v_change_17_, lean_object* v_i_18_){
_start:
{
uint8_t v___x_19_; 
v___x_19_ = lp_agiBlueprint___private_F3Lower_0__FullFrontier_flipped___redArg(v_old_16_, v_change_17_, v_i_18_);
return v___x_19_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3Lower_0__FullFrontier_flipped___boxed(lean_object* v_k_20_, lean_object* v_old_21_, lean_object* v_change_22_, lean_object* v_i_23_){
_start:
{
uint8_t v_res_24_; lean_object* v_r_25_; 
v_res_24_ = lp_agiBlueprint___private_F3Lower_0__FullFrontier_flipped(v_k_20_, v_old_21_, v_change_22_, v_i_23_);
lean_dec(v_change_22_);
lean_dec(v_k_20_);
v_r_25_ = lean_box(v_res_24_);
return v_r_25_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint___private_F3Lower_0__FullFrontier_sparseFamily(lean_object* v_k_26_, lean_object* v_old_27_, lean_object* v_i_28_, lean_object* v_a_29_){
_start:
{
lean_object* v___x_30_; lean_object* v___x_3__overap_31_; lean_object* v___x_32_; uint8_t v___x_33_; 
lean_inc_ref(v_old_27_);
v___x_30_ = lean_alloc_closure((void*)(lp_agiBlueprint___private_F3Lower_0__FullFrontier_flipped___boxed), 4, 2);
lean_closure_set(v___x_30_, 0, v_k_26_);
lean_closure_set(v___x_30_, 1, v_old_27_);
v___x_3__overap_31_ = l_Fin_cases___redArg(v_old_27_, v___x_30_, v_i_28_);
lean_dec_ref(v_old_27_);
v___x_32_ = lean_apply_1(v___x_3__overap_31_, v_a_29_);
v___x_33_ = lean_unbox(v___x_32_);
return v___x_33_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3Lower_0__FullFrontier_sparseFamily___boxed(lean_object* v_k_34_, lean_object* v_old_35_, lean_object* v_i_36_, lean_object* v_a_37_){
_start:
{
uint8_t v_res_38_; lean_object* v_r_39_; 
v_res_38_ = lp_agiBlueprint___private_F3Lower_0__FullFrontier_sparseFamily(v_k_34_, v_old_35_, v_i_36_, v_a_37_);
lean_dec(v_i_36_);
v_r_39_ = lean_box(v_res_38_);
return v_r_39_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_F3TreeLower(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F3Lower(uint8_t builtin) {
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
res = initialize_agiBlueprint_F3TreeLower(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
