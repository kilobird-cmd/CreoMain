#pragma once
#include "stdafx.h"
//#include "CommonFunc.h"

//函数声明
void OKAction(char* dialog, char* component, ProAppData data);			//功能02_01
void CancelAction(char* dialog, char* component, ProAppData data);		//功能02_02

ProError UserAsmCompFilter(ProFeature* feature, ProAppData app_data);					//功能03_02_02,用于访问作为装配组件的特征的过滤器
ProError ParameterActionFn(ProParameter* param, ProError status, ProAppData app_data);	//功能03_02_01_01,参数动作功能
ProError selParametersGet(ProModelitem modelitem, ProParameter** p_data);				//功能03_07，所选模型的参数的获取
ProError SolidFeatVisit(ProFeature* p_feature, ProAppData app_data);					//功能03_02_03,实体特征的访问

