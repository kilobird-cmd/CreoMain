#include "stdafx.h"
#include "jojoUtils.h"
#define OK 1
#define CANCEL 0

//“确定”按钮的操作函数
void OKAction(char* dialog, char* component, ProAppData data)
{
	ProError status;

	status = ProUIDialogExit(dialog, OK);

}

//“取消”按钮的操作函数
void CancelAction(char* dialog, char* component, ProAppData data)
{
	ProError status;

	status = ProUIDialogExit(dialog, CANCEL);
}

//功能03_02_02,用于访问作为装配组件的特征的过滤器
ProError UserAsmCompFilter(ProFeature* feature, ProAppData app_data)
{
	ProError status;
	ProFeattype ftype;
	status = ProFeatureTypeGet(feature, &ftype);
	if (ftype == PRO_FEAT_COMPONENT)
		return(PRO_TK_NO_ERROR);
	return(PRO_TK_CONTINUE);
}

//功能03_02_01_01,参数动作功能
ProError ParameterActionFn(ProParameter* param, ProError status, ProAppData app_data) {
	//获取app_data 的地址
	ProArray* p_array;
	p_array = (ProArray*)(ProParameter**)app_data;
	//给数组赋值，添加
	ProArrayObjectAdd(p_array, -1, 1, param);
	return PRO_TK_NO_ERROR;
}

//功能03_02_01，选取的参数的获取
ProError selParametersGet(ProModelitem modelitem, ProParameter** p_data) {
	//ProMdl model
	//ProModelitem modelitem;
	////获取当前模型
	//ProError status;
	//status = ProMdlCurrentGet(&model);
	//if (status != PRO_TK_NO_ERROR) {
	//	AfxMessageBox(_T("当前不存在模型"));
	//	return status;
	//}
	//ProMdlToModelitem(model, &modelitem);
	//分配内存？什么时候
	ProArrayAlloc(0, sizeof(ProParameter), 1, (ProArray*)p_data);
	//调用访问函数，获取参数
	//status = ProParameterVisit(&modelitem, (ProParameterFilter)ProParaFilter, ParameterActionFn, p_data);
	ProParameterVisit(&modelitem, NULL, ParameterActionFn, p_data);
	return PRO_TK_NO_ERROR;
}

//功能03_02_03,实体特征的访问
ProError SolidFeatVisit(ProFeature* p_feature, ProAppData app_data)
{
	ProFeattype ftype;
	ProFeatureTypeGet(p_feature, &ftype);
	if (ftype == PRO_FEAT_COMPONENT)
		ProArrayObjectAdd((ProArray*)app_data, -1, 1, p_feature);
	return PRO_TK_NO_ERROR;
}

