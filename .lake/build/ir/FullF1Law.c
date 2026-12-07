// Lean compiler output
// Module: FullF1Law
// Imports: public import Init public meta import Init public import FullF1Model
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
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* lean_array_to_list(lean_object*);
lean_object* l_List_foldl___at___00Array_appendList_spec__0___redArg(lean_object*, lean_object*);
lean_object* l_List_reverse___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00FullF1_FeedbackLaw_words_spec__0(lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_FullF1_FeedbackLaw_words___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_FullF1_FeedbackLaw_words___closed__0 = (const lean_object*)&lp_agiBlueprint_FullF1_FeedbackLaw_words___closed__0_value;
static const lean_array_object lp_agiBlueprint_FullF1_FeedbackLaw_words___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_agiBlueprint_FullF1_FeedbackLaw_words___closed__1 = (const lean_object*)&lp_agiBlueprint_FullF1_FeedbackLaw_words___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_FeedbackLaw_words(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_FeedbackLaw_words___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00FullF1_FeedbackLaw_masks_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00FullF1_FeedbackLaw_masks_spec__1(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00FullF1_FeedbackLaw_masks_spec__1___boxed(lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_agiBlueprint_FullF1_FeedbackLaw_masks___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_agiBlueprint_FullF1_FeedbackLaw_masks___closed__0 = (const lean_object*)&lp_agiBlueprint_FullF1_FeedbackLaw_masks___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_FeedbackLaw_masks(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_FeedbackLaw_masks___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00FullF1_FeedbackLaw_tapes_spec__0(lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_FullF1_FeedbackLaw_tapes___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_FullF1_FeedbackLaw_tapes___closed__0 = (const lean_object*)&lp_agiBlueprint_FullF1_FeedbackLaw_tapes___closed__0_value;
static const lean_array_object lp_agiBlueprint_FullF1_FeedbackLaw_tapes___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_agiBlueprint_FullF1_FeedbackLaw_tapes___closed__1 = (const lean_object*)&lp_agiBlueprint_FullF1_FeedbackLaw_tapes___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_FeedbackLaw_tapes(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00FullF1_FeedbackLaw_tapes_spec__1(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00FullF1_FeedbackLaw_tapes_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_FeedbackLaw_tapes___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_elem___at___00FullF1_FeedbackLaw_coveredTape_spec__0(uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_elem___at___00FullF1_FeedbackLaw_coveredTape_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_all___at___00FullF1_FeedbackLaw_coveredTape_spec__1(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_all___at___00FullF1_FeedbackLaw_coveredTape_spec__1___boxed(lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_FeedbackLaw_coveredTape(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_FeedbackLaw_coveredTape___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00FullF1_FeedbackLaw_words_spec__0(lean_object* v_a_1_, lean_object* v_a_2_){
_start:
{
if (lean_obj_tag(v_a_1_) == 0)
{
lean_object* v___x_3_; 
v___x_3_ = lean_array_to_list(v_a_2_);
return v___x_3_;
}
else
{
lean_object* v_head_4_; lean_object* v_tail_5_; lean_object* v___x_7_; uint8_t v_isShared_8_; uint8_t v_isSharedCheck_22_; 
v_head_4_ = lean_ctor_get(v_a_1_, 0);
v_tail_5_ = lean_ctor_get(v_a_1_, 1);
v_isSharedCheck_22_ = !lean_is_exclusive(v_a_1_);
if (v_isSharedCheck_22_ == 0)
{
v___x_7_ = v_a_1_;
v_isShared_8_ = v_isSharedCheck_22_;
goto v_resetjp_6_;
}
else
{
lean_inc(v_tail_5_);
lean_inc(v_head_4_);
lean_dec(v_a_1_);
v___x_7_ = lean_box(0);
v_isShared_8_ = v_isSharedCheck_22_;
goto v_resetjp_6_;
}
v_resetjp_6_:
{
uint8_t v___x_9_; lean_object* v___x_10_; lean_object* v___x_12_; 
v___x_9_ = 0;
v___x_10_ = lean_box(v___x_9_);
lean_inc(v_head_4_);
if (v_isShared_8_ == 0)
{
lean_ctor_set(v___x_7_, 1, v_head_4_);
lean_ctor_set(v___x_7_, 0, v___x_10_);
v___x_12_ = v___x_7_;
goto v_reusejp_11_;
}
else
{
lean_object* v_reuseFailAlloc_21_; 
v_reuseFailAlloc_21_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_21_, 0, v___x_10_);
lean_ctor_set(v_reuseFailAlloc_21_, 1, v_head_4_);
v___x_12_ = v_reuseFailAlloc_21_;
goto v_reusejp_11_;
}
v_reusejp_11_:
{
uint8_t v___x_13_; lean_object* v___x_14_; lean_object* v___x_15_; lean_object* v___x_16_; lean_object* v___x_17_; lean_object* v___x_18_; lean_object* v___x_19_; 
v___x_13_ = 1;
v___x_14_ = lean_box(v___x_13_);
v___x_15_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_15_, 0, v___x_14_);
lean_ctor_set(v___x_15_, 1, v_head_4_);
v___x_16_ = lean_box(0);
v___x_17_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_17_, 0, v___x_15_);
lean_ctor_set(v___x_17_, 1, v___x_16_);
v___x_18_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_18_, 0, v___x_12_);
lean_ctor_set(v___x_18_, 1, v___x_17_);
v___x_19_ = l_List_foldl___at___00Array_appendList_spec__0___redArg(v_a_2_, v___x_18_);
v_a_1_ = v_tail_5_;
v_a_2_ = v___x_19_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_FeedbackLaw_words(lean_object* v_x_27_){
_start:
{
lean_object* v_zero_28_; uint8_t v_isZero_29_; 
v_zero_28_ = lean_unsigned_to_nat(0u);
v_isZero_29_ = lean_nat_dec_eq(v_x_27_, v_zero_28_);
if (v_isZero_29_ == 1)
{
lean_object* v___x_30_; 
v___x_30_ = ((lean_object*)(lp_agiBlueprint_FullF1_FeedbackLaw_words___closed__0));
return v___x_30_;
}
else
{
lean_object* v_one_31_; lean_object* v_n_32_; lean_object* v___x_33_; lean_object* v___x_34_; lean_object* v___x_35_; 
v_one_31_ = lean_unsigned_to_nat(1u);
v_n_32_ = lean_nat_sub(v_x_27_, v_one_31_);
v___x_33_ = lp_agiBlueprint_FullF1_FeedbackLaw_words(v_n_32_);
lean_dec(v_n_32_);
v___x_34_ = ((lean_object*)(lp_agiBlueprint_FullF1_FeedbackLaw_words___closed__1));
v___x_35_ = lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00FullF1_FeedbackLaw_words_spec__0(v___x_33_, v___x_34_);
return v___x_35_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_FeedbackLaw_words___boxed(lean_object* v_x_36_){
_start:
{
lean_object* v_res_37_; 
v_res_37_ = lp_agiBlueprint_FullF1_FeedbackLaw_words(v_x_36_);
lean_dec(v_x_36_);
return v_res_37_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00FullF1_FeedbackLaw_masks_spec__0(lean_object* v_left_38_, lean_object* v_a_39_, lean_object* v_a_40_){
_start:
{
if (lean_obj_tag(v_a_39_) == 0)
{
lean_object* v___x_41_; 
lean_dec(v_left_38_);
v___x_41_ = l_List_reverse___redArg(v_a_40_);
return v___x_41_;
}
else
{
lean_object* v_head_42_; lean_object* v_tail_43_; lean_object* v___x_45_; uint8_t v_isShared_46_; uint8_t v_isSharedCheck_52_; 
v_head_42_ = lean_ctor_get(v_a_39_, 0);
v_tail_43_ = lean_ctor_get(v_a_39_, 1);
v_isSharedCheck_52_ = !lean_is_exclusive(v_a_39_);
if (v_isSharedCheck_52_ == 0)
{
v___x_45_ = v_a_39_;
v_isShared_46_ = v_isSharedCheck_52_;
goto v_resetjp_44_;
}
else
{
lean_inc(v_tail_43_);
lean_inc(v_head_42_);
lean_dec(v_a_39_);
v___x_45_ = lean_box(0);
v_isShared_46_ = v_isSharedCheck_52_;
goto v_resetjp_44_;
}
v_resetjp_44_:
{
lean_object* v___x_47_; lean_object* v___x_49_; 
lean_inc(v_left_38_);
v___x_47_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_47_, 0, v_left_38_);
lean_ctor_set(v___x_47_, 1, v_head_42_);
if (v_isShared_46_ == 0)
{
lean_ctor_set(v___x_45_, 1, v_a_40_);
lean_ctor_set(v___x_45_, 0, v___x_47_);
v___x_49_ = v___x_45_;
goto v_reusejp_48_;
}
else
{
lean_object* v_reuseFailAlloc_51_; 
v_reuseFailAlloc_51_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_51_, 0, v___x_47_);
lean_ctor_set(v_reuseFailAlloc_51_, 1, v_a_40_);
v___x_49_ = v_reuseFailAlloc_51_;
goto v_reusejp_48_;
}
v_reusejp_48_:
{
v_a_39_ = v_tail_43_;
v_a_40_ = v___x_49_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00FullF1_FeedbackLaw_masks_spec__1(lean_object* v_r_53_, lean_object* v_a_54_, lean_object* v_a_55_){
_start:
{
if (lean_obj_tag(v_a_54_) == 0)
{
lean_object* v___x_56_; 
v___x_56_ = lean_array_to_list(v_a_55_);
return v___x_56_;
}
else
{
lean_object* v_head_57_; lean_object* v_tail_58_; lean_object* v___x_59_; lean_object* v___x_60_; lean_object* v___x_61_; lean_object* v___x_62_; 
v_head_57_ = lean_ctor_get(v_a_54_, 0);
lean_inc(v_head_57_);
v_tail_58_ = lean_ctor_get(v_a_54_, 1);
lean_inc(v_tail_58_);
lean_dec_ref_known(v_a_54_, 2);
v___x_59_ = lp_agiBlueprint_FullF1_FeedbackLaw_words(v_r_53_);
v___x_60_ = lean_box(0);
v___x_61_ = lp_agiBlueprint_List_mapTR_loop___at___00FullF1_FeedbackLaw_masks_spec__0(v_head_57_, v___x_59_, v___x_60_);
v___x_62_ = l_List_foldl___at___00Array_appendList_spec__0___redArg(v_a_55_, v___x_61_);
v_a_54_ = v_tail_58_;
v_a_55_ = v___x_62_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00FullF1_FeedbackLaw_masks_spec__1___boxed(lean_object* v_r_64_, lean_object* v_a_65_, lean_object* v_a_66_){
_start:
{
lean_object* v_res_67_; 
v_res_67_ = lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00FullF1_FeedbackLaw_masks_spec__1(v_r_64_, v_a_65_, v_a_66_);
lean_dec(v_r_64_);
return v_res_67_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_FeedbackLaw_masks(lean_object* v_r_70_){
_start:
{
lean_object* v___x_71_; lean_object* v___x_72_; lean_object* v___x_73_; 
v___x_71_ = lp_agiBlueprint_FullF1_FeedbackLaw_words(v_r_70_);
v___x_72_ = ((lean_object*)(lp_agiBlueprint_FullF1_FeedbackLaw_masks___closed__0));
v___x_73_ = lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00FullF1_FeedbackLaw_masks_spec__1(v_r_70_, v___x_71_, v___x_72_);
return v___x_73_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_FeedbackLaw_masks___boxed(lean_object* v_r_74_){
_start:
{
lean_object* v_res_75_; 
v_res_75_ = lp_agiBlueprint_FullF1_FeedbackLaw_masks(v_r_74_);
lean_dec(v_r_74_);
return v_res_75_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00FullF1_FeedbackLaw_tapes_spec__0(lean_object* v_mask_76_, lean_object* v_a_77_, lean_object* v_a_78_){
_start:
{
if (lean_obj_tag(v_a_77_) == 0)
{
lean_object* v___x_79_; 
lean_dec_ref(v_mask_76_);
v___x_79_ = l_List_reverse___redArg(v_a_78_);
return v___x_79_;
}
else
{
lean_object* v_head_80_; lean_object* v_tail_81_; lean_object* v___x_83_; uint8_t v_isShared_84_; uint8_t v_isSharedCheck_90_; 
v_head_80_ = lean_ctor_get(v_a_77_, 0);
v_tail_81_ = lean_ctor_get(v_a_77_, 1);
v_isSharedCheck_90_ = !lean_is_exclusive(v_a_77_);
if (v_isSharedCheck_90_ == 0)
{
v___x_83_ = v_a_77_;
v_isShared_84_ = v_isSharedCheck_90_;
goto v_resetjp_82_;
}
else
{
lean_inc(v_tail_81_);
lean_inc(v_head_80_);
lean_dec(v_a_77_);
v___x_83_ = lean_box(0);
v_isShared_84_ = v_isSharedCheck_90_;
goto v_resetjp_82_;
}
v_resetjp_82_:
{
lean_object* v___x_86_; 
lean_inc_ref(v_mask_76_);
if (v_isShared_84_ == 0)
{
lean_ctor_set(v___x_83_, 1, v_head_80_);
lean_ctor_set(v___x_83_, 0, v_mask_76_);
v___x_86_ = v___x_83_;
goto v_reusejp_85_;
}
else
{
lean_object* v_reuseFailAlloc_89_; 
v_reuseFailAlloc_89_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_89_, 0, v_mask_76_);
lean_ctor_set(v_reuseFailAlloc_89_, 1, v_head_80_);
v___x_86_ = v_reuseFailAlloc_89_;
goto v_reusejp_85_;
}
v_reusejp_85_:
{
lean_object* v___x_87_; 
v___x_87_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_87_, 0, v___x_86_);
lean_ctor_set(v___x_87_, 1, v_a_78_);
v_a_77_ = v_tail_81_;
v_a_78_ = v___x_87_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_FeedbackLaw_tapes(lean_object* v_r_95_, lean_object* v_x_96_){
_start:
{
lean_object* v_zero_97_; uint8_t v_isZero_98_; 
v_zero_97_ = lean_unsigned_to_nat(0u);
v_isZero_98_ = lean_nat_dec_eq(v_x_96_, v_zero_97_);
if (v_isZero_98_ == 1)
{
lean_object* v___x_99_; 
v___x_99_ = ((lean_object*)(lp_agiBlueprint_FullF1_FeedbackLaw_tapes___closed__0));
return v___x_99_;
}
else
{
lean_object* v_one_100_; lean_object* v_n_101_; lean_object* v___x_102_; lean_object* v___x_103_; lean_object* v___x_104_; 
v_one_100_ = lean_unsigned_to_nat(1u);
v_n_101_ = lean_nat_sub(v_x_96_, v_one_100_);
v___x_102_ = lp_agiBlueprint_FullF1_FeedbackLaw_masks(v_r_95_);
v___x_103_ = ((lean_object*)(lp_agiBlueprint_FullF1_FeedbackLaw_tapes___closed__1));
v___x_104_ = lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00FullF1_FeedbackLaw_tapes_spec__1(v_r_95_, v_n_101_, v___x_102_, v___x_103_);
lean_dec(v_n_101_);
return v___x_104_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00FullF1_FeedbackLaw_tapes_spec__1(lean_object* v_r_105_, lean_object* v_n_106_, lean_object* v_a_107_, lean_object* v_a_108_){
_start:
{
if (lean_obj_tag(v_a_107_) == 0)
{
lean_object* v___x_109_; 
v___x_109_ = lean_array_to_list(v_a_108_);
return v___x_109_;
}
else
{
lean_object* v_head_110_; lean_object* v_tail_111_; lean_object* v___x_112_; lean_object* v___x_113_; lean_object* v___x_114_; lean_object* v___x_115_; 
v_head_110_ = lean_ctor_get(v_a_107_, 0);
lean_inc(v_head_110_);
v_tail_111_ = lean_ctor_get(v_a_107_, 1);
lean_inc(v_tail_111_);
lean_dec_ref_known(v_a_107_, 2);
v___x_112_ = lp_agiBlueprint_FullF1_FeedbackLaw_tapes(v_r_105_, v_n_106_);
v___x_113_ = lean_box(0);
v___x_114_ = lp_agiBlueprint_List_mapTR_loop___at___00FullF1_FeedbackLaw_tapes_spec__0(v_head_110_, v___x_112_, v___x_113_);
v___x_115_ = l_List_foldl___at___00Array_appendList_spec__0___redArg(v_a_108_, v___x_114_);
v_a_107_ = v_tail_111_;
v_a_108_ = v___x_115_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00FullF1_FeedbackLaw_tapes_spec__1___boxed(lean_object* v_r_117_, lean_object* v_n_118_, lean_object* v_a_119_, lean_object* v_a_120_){
_start:
{
lean_object* v_res_121_; 
v_res_121_ = lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00FullF1_FeedbackLaw_tapes_spec__1(v_r_117_, v_n_118_, v_a_119_, v_a_120_);
lean_dec(v_n_118_);
lean_dec(v_r_117_);
return v_res_121_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_FeedbackLaw_tapes___boxed(lean_object* v_r_122_, lean_object* v_x_123_){
_start:
{
lean_object* v_res_124_; 
v_res_124_ = lp_agiBlueprint_FullF1_FeedbackLaw_tapes(v_r_122_, v_x_123_);
lean_dec(v_x_123_);
lean_dec(v_r_122_);
return v_res_124_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_elem___at___00FullF1_FeedbackLaw_coveredTape_spec__0(uint8_t v_a_125_, lean_object* v_x_126_){
_start:
{
if (lean_obj_tag(v_x_126_) == 0)
{
uint8_t v___x_127_; 
v___x_127_ = 0;
return v___x_127_;
}
else
{
if (v_a_125_ == 0)
{
lean_object* v_head_128_; uint8_t v___x_129_; 
v_head_128_ = lean_ctor_get(v_x_126_, 0);
v___x_129_ = lean_unbox(v_head_128_);
if (v___x_129_ == 0)
{
uint8_t v___x_130_; 
v___x_130_ = 1;
return v___x_130_;
}
else
{
lean_object* v_tail_131_; 
v_tail_131_ = lean_ctor_get(v_x_126_, 1);
v_x_126_ = v_tail_131_;
goto _start;
}
}
else
{
lean_object* v_head_133_; uint8_t v___x_134_; 
v_head_133_ = lean_ctor_get(v_x_126_, 0);
v___x_134_ = lean_unbox(v_head_133_);
if (v___x_134_ == 0)
{
lean_object* v_tail_135_; 
v_tail_135_ = lean_ctor_get(v_x_126_, 1);
v_x_126_ = v_tail_135_;
goto _start;
}
else
{
uint8_t v___x_137_; 
v___x_137_ = lean_unbox(v_head_133_);
return v___x_137_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_elem___at___00FullF1_FeedbackLaw_coveredTape_spec__0___boxed(lean_object* v_a_138_, lean_object* v_x_139_){
_start:
{
uint8_t v_a_boxed_140_; uint8_t v_res_141_; lean_object* v_r_142_; 
v_a_boxed_140_ = lean_unbox(v_a_138_);
v_res_141_ = lp_agiBlueprint_List_elem___at___00FullF1_FeedbackLaw_coveredTape_spec__0(v_a_boxed_140_, v_x_139_);
lean_dec(v_x_139_);
v_r_142_ = lean_box(v_res_141_);
return v_r_142_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_all___at___00FullF1_FeedbackLaw_coveredTape_spec__1(lean_object* v_x_143_){
_start:
{
if (lean_obj_tag(v_x_143_) == 0)
{
uint8_t v___x_144_; 
v___x_144_ = 1;
return v___x_144_;
}
else
{
lean_object* v_head_145_; lean_object* v_tail_146_; uint8_t v___y_148_; lean_object* v_fst_150_; lean_object* v_snd_151_; uint8_t v___x_152_; uint8_t v___x_153_; 
v_head_145_ = lean_ctor_get(v_x_143_, 0);
v_tail_146_ = lean_ctor_get(v_x_143_, 1);
v_fst_150_ = lean_ctor_get(v_head_145_, 0);
v_snd_151_ = lean_ctor_get(v_head_145_, 1);
v___x_152_ = 1;
v___x_153_ = lp_agiBlueprint_List_elem___at___00FullF1_FeedbackLaw_coveredTape_spec__0(v___x_152_, v_fst_150_);
if (v___x_153_ == 0)
{
v___y_148_ = v___x_153_;
goto v___jp_147_;
}
else
{
uint8_t v___x_154_; 
v___x_154_ = lp_agiBlueprint_List_elem___at___00FullF1_FeedbackLaw_coveredTape_spec__0(v___x_153_, v_snd_151_);
v___y_148_ = v___x_154_;
goto v___jp_147_;
}
v___jp_147_:
{
if (v___y_148_ == 0)
{
return v___y_148_;
}
else
{
v_x_143_ = v_tail_146_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_all___at___00FullF1_FeedbackLaw_coveredTape_spec__1___boxed(lean_object* v_x_155_){
_start:
{
uint8_t v_res_156_; lean_object* v_r_157_; 
v_res_156_ = lp_agiBlueprint_List_all___at___00FullF1_FeedbackLaw_coveredTape_spec__1(v_x_155_);
lean_dec(v_x_155_);
v_r_157_ = lean_box(v_res_156_);
return v_r_157_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_FeedbackLaw_coveredTape(lean_object* v_tape_158_){
_start:
{
uint8_t v___x_159_; 
v___x_159_ = lp_agiBlueprint_List_all___at___00FullF1_FeedbackLaw_coveredTape_spec__1(v_tape_158_);
return v___x_159_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_FeedbackLaw_coveredTape___boxed(lean_object* v_tape_160_){
_start:
{
uint8_t v_res_161_; lean_object* v_r_162_; 
v_res_161_ = lp_agiBlueprint_FullF1_FeedbackLaw_coveredTape(v_tape_160_);
lean_dec(v_tape_160_);
v_r_162_ = lean_box(v_res_161_);
return v_r_162_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_FullF1Model(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_FullF1Law(uint8_t builtin) {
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
res = initialize_agiBlueprint_FullF1Model(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
