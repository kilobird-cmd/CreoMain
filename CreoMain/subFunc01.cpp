#include "stdafx.h"
#include "CreoMain.h"
#include "subFunc01.h"
#include "jojoUtils.h"


static wchar_t* fins = L"";								//全局变量1
static int globalStaticVar = 0;							//全局变量2
static int LineNUM = 0;									//全局变量3
wchar_t* pMNArray[81] = { nullptr };					//全局变量4
std::map<std::wstring, int> vec01;						//全局变量5
std::map<std::wstring, std::wstring> vec02;				//全局变量6
std::map<std::wstring, std::wstring> vec04;				//全局变量7
std::map<std::wstring, std::wstring> vec05;				//全局变量8

typedef struct user_appdata
{
	FILE* fp;	//该定义在后续写列表信息会用到
	int level;
} UserAppdata;

//除3个static函数，其余外部函数均在jojoUtils.h中声明
static void UserExportTableToExcel(char* dialog, char* button, ProAppData data);
static void UserTableParaModify(char* dialog, char* button, ProAppData data);
static void UserParaModify(char* dialog, char* button, ProAppData data);


//功能01，获取模型名称
ProError subFunc01::GetNACName()
{
	//获取模型树中选择的模型“名称_公共名称”【函数01】
	ProError status;
	ProSelection* sels;
	ProFeature asmcomp;
	ProName wstr3;
	wchar_t* wstr4;
	//ProBoolean* modyOrNot;
	//ProStringToWstring(msgfil, "msg_ugmessage.txt");
	int len = 0;
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	status = ProSelbufferSelectionsGet(&sels);
	status = ProSelectionModelitemGet(sels[0], &asmcomp);   //从模型树中选择1个模型

	if (asmcomp.type == PRO_PART || asmcomp.type == PRO_ASSEMBLY)
	{
		status = ProMdlMdlnameGet(asmcomp.owner, wstr3);
		ProMessageDisplay(mainMsgFile, "USER Model selected were %0w", wstr3);

		status = ProMdlCommonnameGet(asmcomp.owner, &wstr4, nullptr);
		ProMessageDisplay(mainMsgFile, "USER Model selected the comName were %0w", wstr4);

		CString pcMName = _T("");
		pcMName = pcMName + wstr3 + _T("_") + wstr4;

		if (OpenClipboard(NULL))
		{
			len = pcMName.GetLength();
			HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, (len * 2 + 2));
			wchar_t* p = (wchar_t*)GlobalLock(hMem);
			memcpy(p, pcMName.GetBuffer(), (len * 2 + 2));
			GlobalUnlock(hMem);
			EmptyClipboard();

			SetClipboardData(CF_UNICODETEXT, hMem);
			CloseClipboard();
			GlobalFree(hMem);
			ProMessageDisplay(mainMsgFile, "USER string copy to Clipboard were %0w", pcMName);
		}
		ProSelectionarrayFree(sels);
	}
	return PRO_TK_NO_ERROR;
}

//功能02，测试CreoUIEditor中最简单的对话框显示调用
ProError  subFunc01::UiEditor()		//测试UIEditor，函数02
{
	int status;
	int column_count;				//表的列数
	wchar_t** column_labels;		//表的列数
	char** column_names;			//表的列头标题

	int new_column_count = 3;
	char* new_column_names[] = { "Column A", "Column B", "Column C" };  //修改此处，理解表格
	wchar_t* new_column_labels[] = { L"First", L"Second", L"Third" };	//修改此处，理解表格

	//从资源文件"Template01.res" 创建对话框, 函数开关已定义->  #define GD_UI_MAIN02 "Template01"
	ProUIDialogCreate(GD_UI_MAIN01, GD_UI_MAIN01);
	status = ProUIPushbuttonActivateActionSet(GD_UI_MAIN01, "CommitOk", (ProUIAction)OKAction, NULL);
	status = ProUIPushbuttonActivateActionSet(GD_UI_MAIN01, "CommitCancel", (ProUIAction)OKAction, NULL);

	//取列表的列名和列名标签
	ProUITableColumnnamesGet(GD_UI_MAIN01, "LargeTable", &column_count, &column_names);
	ProUITableColumnlabelsGet(GD_UI_MAIN01, "LargeTable", &column_count, &column_labels);

	//将列表的列名指向行
	ProUITableRownamesSet(GD_UI_MAIN01, "LargeTable", column_count, column_names);
	ProUITableRowlabelsSet(GD_UI_MAIN01, "LargeTable", column_count, column_labels);

	//释放检索到的数组
	ProStringarrayFree(column_names, column_count);
	ProWstringarrayFree(column_labels, column_count);

	//修改列表列名和标签
	ProUITableColumnnamesSet(GD_UI_MAIN01, "LargeTable", new_column_count, new_column_names);
	ProUITableColumnlabelsSet(GD_UI_MAIN01, "LargeTable", new_column_count, new_column_labels);

	ProUIDialogActivate(GD_UI_MAIN01, &status);	//显示对话框
	status = ProUIDialogDestroy(GD_UI_MAIN01);	//销毁对话框
	return PRO_TK_NO_ERROR;
}

//功能03_02,回调函数，对每个特征所执行的自定义操作
ProError user_action(ProFeature* feature, ProError status, ProAppData appdata)
{
	int level;
	ProError err;
	ProMdl mdl;
	UserAppdata* appd, appd1;
	ProMdlName modelName;
	ProMdlExtension modelExtension;
	ProModelitem modelitem;
	appd = (UserAppdata*)appdata;
	char mname[PRO_MDLNAME_SIZE];		//列1参数
	char comname[PRO_MDLNAME_SIZE];		//列2参数
	char type[PRO_MDLEXTENSION_SIZE];	//列4参数
	char fin[PRO_MDLEXTENSION_SIZE];	//列6参数
	wchar_t* comName;			//参数2，模型公共名称

	level = appd->level;
	err = ProAsmcompMdlGet(feature, &mdl);
	err = ProMdlMdlnameGet(mdl, modelName);
	ProMdlCommonnameGet(mdl, &comName, nullptr);		//参数2：模型公共名称
	err = ProMdlExtensionGet(mdl, modelExtension);
	ProWstringToString(mname, modelName);		//列1参数
	ProWstringToString(comname, comName);		//列2参数
	ProWstringToString(type, modelExtension);	//列4参数

	ProParameter* p_data;
	ProParamvalue proval;			//遍历获取参数值
	ProParamvalueType value_type;
	CStringW paraVal, rParaVal, lParaVal;
	ProMdlToModelitem(mdl, &modelitem);
	int n;
	selParametersGet(modelitem, &p_data);		//InLine_01自定义外置取参功能函数
	ProArraySizeGet(p_data, &n);
	for (int i = 0; i < n; i++)
	{
		ProParameterValueGet(p_data + i, &proval);
		lParaVal.Format(TEXT("%ls"), (p_data + i)->id);

		if (lParaVal == TEXT("FINISH"))		//此处OR|| 添加其它参数
		{
			ProParamvalueTypeGet(&proval, &value_type);
			switch (value_type)
			{
			case PRO_PARAM_DOUBLE:
				paraVal.Format(TEXT("%f"), proval.value.d_val);
				rParaVal = paraVal;
				ProTKSprintf(fin, "%s", proval.value.s_val);
				break;
			case PRO_PARAM_STRING:
				paraVal.Format(TEXT("%s"), proval.value.s_val);
				rParaVal = paraVal;
				ProTKSprintf(fin, "%s", proval.value.s_val);
				break;
			case PRO_PARAM_BOOLEAN:
				paraVal.Format(TEXT("%ls"), proval.value.l_val);
				//rParaVal = paraVal;
				break;
			case PRO_PARAM_INTEGER:
				paraVal.Format(TEXT("%d"), proval.value.i_val);
				//rParaVal = paraVal;
				break;
			default:
				break;
			}
		}

	}
	std::wstring Name1(modelName);		//子模型名称
	std::wstring Name2(comName);		//子模型公共名称
	std::wstring Name4(modelExtension);		//子模型类型
	std::wstring Name5(rParaVal.GetBuffer(rParaVal.GetLength()), rParaVal.GetLength());	//表面处理

	auto it = vec01.insert({ Name1, 1 });
	if (it.second == false)
		it.first->second++;			//通过迭代器修改value,即累加零件数目
	else
	{
		vec02.insert({ Name1,Name2 });	//公共名称
		vec04.insert({ Name1,Name4 });	//公共名称
		vec05.insert({ Name1,Name5 });	//公共名称
	}
	Name1.clear();
	Name2.clear();
	Name4.clear();
	Name5.clear();

	if (strncmp(type, "ASM", 3) == 0)
	{
		appd1.level = appd->level + 1;
		err = ProSolidFeatVisit((ProSolid)mdl, user_action, UserAsmCompFilter, &appd1);
	}
	if (feature != NULL) return(PRO_TK_NO_ERROR);
	return(PRO_TK_CONTINUE);
}

//功能03_03,	CreoUI中表格内容修改
static void UserTableParaModify(char* dialog, char* button, ProAppData data)
{
	char** selections;
	int selection_count;
	wchar_t* label, * modelTypeLable;
	wchar_t* modelNameLable = NULL;
	int i;
	wchar_t* paraInput = NULL;
	ProUIInputpanelValueGet(GD_UI_MAIN02, "ParaSwop", &paraInput);

	if (paraInput != NULL)
	{
		size_t len = wcslen(paraInput);
		fins = (wchar_t*)malloc((len + 1) * sizeof(wchar_t));
		wcscpy(fins, paraInput);

		ProUITableSelectednamesGet(GD_UI_MAIN02, "LargeTable", &selection_count, &selections);
		for (i = 0; i < selection_count; i = i + 2)
		{
			ProUITableCellLabelGet(GD_UI_MAIN02, "LargeTable", selections[i], selections[i + 1], &label);
			if (label != NULL && ProUtilWstrcmp(label, paraInput) != 0)
				ProUITableCellLabelSet(GD_UI_MAIN02, "LargeTable", selections[i], selections[i + 1], paraInput);
			if (label != NULL)
				ProWstringFree(label);
			ProUITableCellLabelGet(GD_UI_MAIN02, "LargeTable", selections[i], "5", &modelTypeLable);		//此处可延伸判断模型类型，更改钣金asm与prt同名时的参数，此程序后续不表达该功能
			ProUITableCellLabelGet(GD_UI_MAIN02, "LargeTable", selections[i], "2", &modelNameLable);
			ProUIInputpanelValueSet(GD_UI_MAIN02, "PartSel", modelNameLable);
		}

		int result;
		int count = 1;
		while (pMNArray[count] != nullptr && count < 82) {
			count++;
		}
		for (int i = 1; i < count; i++)
		{
			if (wcscmp(modelNameLable, pMNArray[i]) == 0)
			{
				result = i;
			}
		}
		globalStaticVar = result;
		ProStringarrayFree(selections, selection_count);
		ProWstringFree(paraInput);  //释放API分配的内存
		free(fins);
	}
}

//功能03_04,	BOM参数修改
static void UserParaModify(char* dialog, char* button, ProAppData data)
{
	ProMdl pMdlS;
	ProModelitem pModelitem;
	ProParameter param;
	ProParamvalue param_value;

	ProMdlnameRetrieve(pMNArray[globalStaticVar], PRO_MDLFILE_PART, &pMdlS);
	ProMdlToModelitem(pMdlS, &pModelitem);

	ProParameterInit(&pModelitem, L"FINISH", &param);
	ProParameterValueGet(&param, &param_value);

	if (fins != NULL && wcslen(fins) > 0)
	{
		wchar_t new_value[PRO_VALUE_SIZE];			//创建临时副本，防止 fins 被意外修改
		wcscpy_s(new_value, PRO_VALUE_SIZE, fins);  //安全复制

		ProParamvalueSet(&param_value, new_value, PRO_PARAM_STRING);		//确保以 NULL 结尾（wcscpy_s 会自动添加）
		ProParameterValueSet(&param, &param_value);
		MessageBox(NULL, TEXT("参数修改成功"), TEXT("参数修改"), MB_OK);
	}
	else
	{
		MessageBox(NULL, TEXT("参数值无效"), TEXT("错误"), MB_OK);
	}
}

//功能03_05,	将表格导出到Excel.csv文件
static void UserExportTableToExcel(char* dialog, char* button, ProAppData data){
	char name[PRO_MDLNAME_SIZE];
	int* Row;
	char** rValues;
	ProPath cur_path;	//1. 获取当前目录（宽字符）
	ProError err = ProDirectoryCurrentGet(cur_path);
	if (err != PRO_TK_NO_ERROR) {
		AfxMessageBox(L"获取工作目录失败");
		return;
	}

	char curPathChar[PRO_PATH_SIZE];	//2. 构建窄字符路径（用于 ofstream）
	ProWstringToString(curPathChar, cur_path);
	std::string fullPathStr = curPathChar;
	if (!fullPathStr.empty() && fullPathStr.back() != '\\' && fullPathStr.back() != '/')
		fullPathStr += '\\';
	fullPathStr += "JoJo.csv";

	std::wstring fullPathW = cur_path;	//3. 构建宽字符路径（用于 ShellExecute）
	if (!fullPathW.empty() && fullPathW.back() != L'\\' && fullPathW.back() != L'/')
		fullPathW += L'\\';
	fullPathW += L"JoJo.csv";

	std::ofstream fout(fullPathStr, std::ios::binary);	//4. 打开文件（窄字符流）
	if (!fout.is_open()) {
		AfxMessageBox(L"创建文件失败");
		return;
	}
	fout.write("\xEF\xBB\xBF", 3);	//写入 UTF-8 BOM

	char fLine[81];	//5. 写入表头（窄字符）
	wchar_t* Line01 = TEXT("序号,物料编码,物料描述,数量,类型,表面处理");
	ProWstringToString(fLine, Line01);
	fout << fLine << std::endl;

	wchar_t* label_1, * label_2;	//6. 写入表格内容
	for (size_t i = 1; i < LineNUM; i++)
	{
		for (int k = 1; k < 7; k++)
		{
			if (k == 1) {
				fout << i << ",";
			}
			else {
				char iChar[20], kChar[20], chCon[81];
				ProTKSprintf(iChar, "%d", i);
				ProTKSprintf(kChar, "%d", k);
				ProUITableCellLabelGet(GD_UI_MAIN02, "LargeTable", iChar, kChar, &label_1);
				if (label_1 != NULL) {
					ProWstringToString(chCon, label_1);
					fout << chCon << ",";
					ProWstringFree(label_1);
				}
				else {
					fout << ",";  //空单元格
				}
			}
		}
		fout << std::endl;
	}
	fout.close();

	HINSTANCE result = ShellExecute(NULL, L"open", fullPathW.c_str(), NULL, NULL, SW_SHOWNORMAL);	//7. 用 Excel 打开文件（使用宽字符路径）
	if ((INT_PTR)result <= 32) {
		wchar_t msg[PRO_PATH_SIZE + 100];
		wsprintf(msg, L"打开文件失败:\n%ls", fullPathW.c_str());
		AfxMessageBox(msg);
	}
}

//功能03，BOM参数批量修改
ProError subFunc01::BomShow()			//元件汇总显示，函数20,该函数在 subFunc01cpp
{
	int status;
	char** rowName = NULL;
	ProError err;
	UserAppdata appdata;
	ProMdl p_asm;
	ProMdlName modelName;
	wchar_t* common_name;			//参数2，模型公共名称
	ProMdlExtension modelExtension;

	err = ProMdlCurrentGet(&p_asm);
	err = ProMdlMdlnameGet(p_asm, modelName);
	ProMdlCommonnameGet(p_asm, &common_name, nullptr);		//参数2：模型公共名称
	err = ProMdlExtensionGet(p_asm, modelExtension);

	ProLine textAreaVal;
	ProUtilWstrcat(modelName, TEXT(" "));			//将空格作为分割符添加至模型名
	ProUtilWstrcat(modelName, common_name);			//将公共名称添加至空格后
	wcscat(textAreaVal, modelName);

	appdata.level = 1;
	err = ProSolidFeatVisit((ProSolid)p_asm, user_action, UserAsmCompFilter, &appdata);

	int new_column_count = 6;
	char* new_column_names[] = { "1","2","3","4","5","6" };	//列表名，相当于地址
	wchar_t* new_column_labels[] = { TEXT("序号"),TEXT("物料编码"), TEXT("物料描述"), TEXT("数量"), TEXT("类型"), TEXT("表面处理") };//列表标签
	ProUIDialogCreate(GD_UI_MAIN02, GD_UI_MAIN02);
	ProUIPushbuttonActivateActionSet(GD_UI_MAIN02, "ModifySelectButton", UserTableParaModify, NULL);
	ProUIPushbuttonActivateActionSet(GD_UI_MAIN02, "PartGenerate", UserParaModify, NULL);
	//ProUIPushbuttonActivateActionSet(GD_UI_MAIN02, "ModifySelectButton", UserTableDialogSelectionsToggle, NULL);
	ProUIPushbuttonActivateActionSet(GD_UI_MAIN02, "SaveTableAs", UserExportTableToExcel, NULL);
	status = ProUIPushbuttonActivateActionSet(GD_UI_MAIN02, "CommitOk", (ProUIAction)OKAction, NULL);
	status = ProUIPushbuttonActivateActionSet(GD_UI_MAIN02, "CommitCancel", (ProUIAction)OKAction, NULL);

	ProUIDialogWidthSet(GD_UI_MAIN02, 800);
	ProUIDialogHeightSet(GD_UI_MAIN02, 600);

	ProUITextareaValueSet(GD_UI_MAIN02, (char*)"TextArea1", textAreaVal);
	ProUITableColumnnamesSet(GD_UI_MAIN02, "TextArea1", new_column_count, new_column_names);	//修改列表列名(相当于地址，不可见)
	ProUITableColumnnamesSet(GD_UI_MAIN02, "LargeTable", new_column_count, new_column_names);	//修改列表列名(相当于地址，不可见)
	ProUITableColumnlabelsSet(GD_UI_MAIN02, "LargeTable", new_column_count, new_column_labels);	//修改列表列标签(可见文本)

	ProUITableColumnWidthSet(GD_UI_MAIN02, "LargeTable", "1", 3);		//设置表列1宽为3
	ProUITableColumnWidthSet(GD_UI_MAIN02, "LargeTable", "2", 18);		//设置表列2宽为18，如下类推
	ProUITableColumnWidthSet(GD_UI_MAIN02, "LargeTable", "3", 14);
	ProUITableColumnWidthSet(GD_UI_MAIN02, "LargeTable", "4", 3);
	ProUITableColumnWidthSet(GD_UI_MAIN02, "LargeTable", "5", 3);
	ProUITableColumnWidthSet(GD_UI_MAIN02, "LargeTable", "6", 12);

	int m = 0;
	int rowSize = vec01.size();
	char** new_row_names = new char* [rowSize];
	wchar_t** new_row_labels = new wchar_t* [rowSize];

	for (int i = 0; i < rowSize; ++i)					//分配第一列左侧内容的内存并复制字符串
	{
		char buffer[32];
		sprintf_s(buffer, sizeof(buffer), "%d", i + 1);
		new_row_names[i] = _strdup(buffer);				//Windows 下的 strdup
		new_row_labels[i] = _wcsdup(std::to_wstring(i + 1).c_str());
	}
	ProUITableRownamesSet(GD_UI_MAIN02, "LargeTable", rowSize, new_row_names);
	ProUITableRowlabelsSet(GD_UI_MAIN02, "LargeTable", rowSize, new_row_labels);

	for (const auto& e : vec01)
	{
		wchar_t namebuf[81], comNbuf[80], pNumbuf[8], typebuf[4], finibuf[32];
		wcscpy_s(namebuf, 81, e.first.c_str());				//02模型名称

		auto it02 = vec02.find(e.first.c_str());
		if (it02 != vec02.end())
			wcscpy_s(comNbuf, 80, it02->second.c_str());	//03公共名称

		_itow_s(e.second, pNumbuf, 8, 10);					//04元件数量

		auto it04 = vec04.find(e.first.c_str());
		if (it04 != vec04.end())
			wcscpy_s(typebuf, 4, it04->second.c_str());		//05模型类型

		auto it05 = vec05.find(e.first.c_str());
		if (it05 != vec05.end())
			wcscpy_s(finibuf, 32, it05->second.c_str());	//06表面处理

		m++;
		char cRow[32];
		wchar_t wRow[32];
		ProTKSprintf(cRow, "%d", m);		//等同于  _itoa_s(m, buffer, sizeof(buffer), 10); //10 表示十进制
		ProTKSwprintf(wRow, TEXT("%d"), m);

		if (wcscmp(typebuf, TEXT("ASM")) == 0)
			ProUITableCellForegroundColorSet(GD_UI_MAIN02, "LargeTable", cRow, (char*)"5", PRO_UI_COLOR_BLUE);		//组件前景色(字体)颜色设置
		//ProUITableCellBackgroundColorSet(GD_UI_MAIN02, "LargeTable", cRow, (char*)"5", PRO_UI_COLOR_ACTIVE_WINDOW_BORDER);	//组件背景色设置

		ProUITableCellLabelSet(GD_UI_MAIN02, "LargeTable", cRow, (char*)"1", wRow);			//列1，序列
		ProUITableCellLabelSet(GD_UI_MAIN02, "LargeTable", cRow, (char*)"2", namebuf);		//列2，模型名称
		ProUITableCellLabelSet(GD_UI_MAIN02, "LargeTable", cRow, (char*)"3", comNbuf);		//列3，公共名称
		ProUITableCellLabelSet(GD_UI_MAIN02, "LargeTable", cRow, (char*)"4", pNumbuf);		//列4，模型数量
		ProUITableCellLabelSet(GD_UI_MAIN02, "LargeTable", cRow, (char*)"5", typebuf);		//列5，模型类型
		ProUITableCellLabelSet(GD_UI_MAIN02, "LargeTable", cRow, (char*)"6", finibuf);		//列6，表面处理

		pMNArray[m] = _wcsdup(namebuf);														//创建独立副本
	}
	LineNUM = m;									//记录该处模型种类数，即表行数，避免后续重复去取值
	ProUIDialogActivate(GD_UI_MAIN02, &status);		//显示对话框
	status = ProUIDialogDestroy(GD_UI_MAIN02);		//销毁对话框
	for (int i = 0; i < rowSize; ++i)
	{
		free(new_row_names[i]);			//strdup 使用 free 释放
		free(new_row_labels[i]);		//使用后记得释放内存
	}

	delete[] new_row_names;
	delete[] new_row_labels;
	vec01.clear();
	vec02.clear();
	vec04.clear();
	vec05.clear();
	return(PRO_TK_NO_ERROR);
}