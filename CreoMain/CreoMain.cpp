//CreoMain.cpp : 定义 DLL 的初始化例程。
#include "stdafx.h"
#include "CreoMain.h"
#include "subFunc01.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

BEGIN_MESSAGE_MAP(CCreoMainApp, CWinApp)
END_MESSAGE_MAP()

CCreoMainApp::CCreoMainApp()
{
	//CCreoMainApp 构造
}

CCreoMainApp theApp;//唯一的一个 CCreoMainApp 对象

//CCreoMainApp 初始化
BOOL CCreoMainApp::InitInstance()
{
	CWinApp::InitInstance();

	return TRUE;
}
static uiCmdAccessState AccessDefault(uiCmdAccessMode access_mode)
{
	return(ACCESS_AVAILABLE);
}


uiCmdAccessState SelectOneMdlAccess(uiCmdAccessMode mode)
{
	//该函数相当于一个开关，起的作用是
	//如果选择的是part或asm元件，则执行ProCmdActionAdd()第三个参数的函数,
	//如果没有选择，则ProMenubarmenuPushbuttonAdd是灰色的，不可选
	uiCmdAccessState access_result;
	ProError status;
	ProSelection* sels;
	int size;

	access_result = ACCESS_REMOVE;

	status = ProSelbufferSelectionsGet(&sels);
	if (status != PRO_TK_NO_ERROR)
		return access_result;



	status = ProArraySizeGet(sels, &size);
	if (status != PRO_TK_NO_ERROR)
		return access_result;

	if (size == 1)
	{
		ProAsmcomp asmcomp;
		status = ProSelectionModelitemGet(sels[0], &asmcomp);
		if (asmcomp.type == PRO_FEATURE)
		{
			ProFeattype ftype;
			status = ProFeatureTypeGet(&asmcomp, &ftype);
			if (ftype == PRO_FEAT_COMPONENT)
			{
				access_result = ACCESS_AVAILABLE;
			}
		}

		if (asmcomp.type == PRO_PART || asmcomp.type == PRO_ASSEMBLY)
		{
			ProAsmcomppath path;
			status = ProSelectionAsmcomppathGet(sels[0], &path);
			if (path.table_num > 0)
			{
				access_result = ACCESS_AVAILABLE;
			}
		}
	}
	ProSelectionarrayFree(sels);
	return access_result;
}

void Demo1()
{
	subFunc01 Fun01;
	Fun01.GetNACName();		//获取模型公共名称，	该01函数在 subFunc01cpp
}
void Demo2()
{
	subFunc01 sub02;
	sub02.UiEditor();		//测试CreoUIEditor中最简单的对话框显示调用，		该02函数在 subFunc01cpp
}
void Demo3()
{
	subFunc01 sub03;
	sub03.BomShow();		//BOM显示及参数指修改，	该03函数在 subFunc01cpp
}
extern "C" int user_initialize()
{
	int proe_wchar_size;
	int protk_wchar_size = sizeof(wchar_t);
	if (ProWcharSizeVerify(protk_wchar_size, &proe_wchar_size) != PRO_TK_NO_ERROR)
	{	//检查编译DLL时使用的 wchar_t字符与Creo环境是否一致
		ProMessageDisplay(mainMsgFile, "USER wchar_t size is %0d,should be %1d", &protk_wchar_size, &proe_wchar_size);
		return (PRO_TK_NO_ERROR);
	}
	ProError status;
	ProFileName  MsgFile;
	ProStringToWstring(MsgFile, "IconMessage.txt");  //注意此处的IconMessage与后面的text文件夹下的IconMessage.txt文件名必须相同 
	uiCmdCmdId BTNcmd01, BTNcmd02, BTNcmd03;
	status = ProMenubarMenuAdd("MainMenu", "Function", "Help", PRO_B_TRUE, MsgFile);
	ProCmdActionAdd("PushButton1_Act", (uiCmdCmdActFn)Demo1, 5, SelectOneMdlAccess, PRO_B_TRUE, PRO_B_TRUE, &BTNcmd01);
	ProMenubarmenuPushbuttonAdd("MainMenu", "PushButton", "Func01", "Func01Tip", NULL, PRO_B_TRUE, BTNcmd01, MsgFile);
	ProCmdActionAdd("PushButton2_Act", (uiCmdCmdActFn)Demo2, 12, AccessDefault, PRO_B_TRUE, PRO_B_TRUE, &BTNcmd02);
	ProMenubarmenuPushbuttonAdd("MainMenu", "PushButton2", "Func02", "Func02Tip", NULL, PRO_B_TRUE, BTNcmd02, MsgFile);
	ProCmdActionAdd("PushButton3_Act", (uiCmdCmdActFn)Demo3, 12, AccessDefault, PRO_B_TRUE, PRO_B_TRUE, &BTNcmd03);
	ProMenubarmenuPushbuttonAdd("MainMenu", "PushButton3", "Func03", "Func03Tip", NULL, PRO_B_TRUE, BTNcmd03, MsgFile);
	return status;
}
extern  "C" void user_terminate()
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
}
