//stdafx.h : 标准系统包含文件的包含文件，
//或是经常使用但不常更改的
//特定于项目的包含文件

#pragma once

#ifndef VC_EXTRALEAN
#define VC_EXTRALEAN            //从 Windows 头中排除极少使用的资料
#endif

#include "targetver.h"

#define _ATL_CSTRING_EXPLICIT_CONSTRUCTORS      //某些 CString 构造函数将是显式的

#include <afxwin.h>         //MFC 核心组件和标准组件
#include <afxext.h>         //MFC 扩展

#ifndef _AFX_NO_OLE_SUPPORT
#include <afxole.h>         //MFC OLE 类
#include <afxodlgs.h>       //MFC OLE 对话框类
#include <afxdisp.h>        //MFC 自动化类
#endif //_AFX_NO_OLE_SUPPORT

#ifndef _AFX_NO_DB_SUPPORT
#include <afxdb.h>                      //MFC ODBC 数据库类
#endif //_AFX_NO_DB_SUPPORT

#ifndef _AFX_NO_DAO_SUPPORT
#include <afxdao.h>                     //MFC DAO 数据库类
#endif //_AFX_NO_DAO_SUPPORT

#ifndef _AFX_NO_OLE_SUPPORT
#include <afxdtctl.h>           //MFC 对 Internet Explorer 4 公共控件的支持
#endif
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>                     //MFC 对 Windows 公共控件的支持
#endif //_AFX_NO_AFXCMN_SUPPORT

//C++类的头文件
#include <string>
#include <vector>
#include <map>
#include <iostream>
#include <fstream>

using namespace std;

#define mainMsgFile L"msg_ugmessage.txt"	//由subFunc01.cpp和CreoMain.cpp共用
#define GD_UI_MAIN01 "CreoUI"			//对应..\CreoMain\text\resource中的CreoUI.res
#define GD_UI_MAIN02 "BOMList"			//对应..\CreoMain\text\resource中的BOMList.res


//Creo相关头文件
#include "CreoMain.h"
#include "ProToolkit.h"
#include "ProTool.h"
#include <ProUtil.h>
#include <TestError.h>
#include <ProMdl.h>
#include <ProMenu.h>
#include <ProMessage.h>
#include <ProMenubar.h>
#include <ProSolid.h>
#include <ProFeatType.h>
#include <ProSelbuffer.h>
#include <ProFeature.h>
#include <ProLayerstate.h>
#include <ProLayer.h>
#include <ProModelitem.h>
#include <ProObjects.h>
#include <ProQuilt.h>
#include "ProRelSet.h"

#include <ProSelection.h>
#include <ProSurface.h>
#include <ProSimprep.h>
#include <ProSimprepdata.h>

#include <ProUITextarea.h>
#include <ProTKRunTime.h>
#include <ProToolkitDll.h>
#include <ProUI.h>
#include <ProUIDialog.h>
#include <ProUIMessage.h>
#include <ProUIPushbutton.h>
#include <ProUITable.h>
#include <ProUIOptionmenu.h>
#include <ProUILabel.h>
#include <ProUICmd.h>
#include <ProUIInputpanel.h>
#include <ProWindows.h>
#include <ProWstring.h>
#include <ProXsec.h>
#include <UtilCollect.h>
#include <UtilFeats.h>
#include <UtilFiles.h>

#include <UtilMessage.h>
#include <UtilNames.h>
#include <UtilString.h>
#include <UtilTypes.h>
#include <PTApplsUnicodeUtils.h>

#include <ProAnnotationFeat.h>
#include <ProAnnotationElem.h>
#include <ProPopupmenu.h>
#include <ProGtol.h>
#include <ProParameter.h>
#include "PTAFExamples.h"
#include <ProWTUtils.h>