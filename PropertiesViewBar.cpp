// This is a part of the Microsoft Foundation Classes C++ library.
// Copyright (c) Microsoft Corporation.  All rights reserved.
//
// This source code is only intended as a supplement to the
// Microsoft Foundation Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding the
// Microsoft Foundation Classes product.

#include "stdafx.h"
#include <memory>
#include "TopoGraphicxGIS.h"
#include "MainFrm.h"
#include "CustomProperties.h"
#include "PropertiesViewBar.h"
#include "UserDefines.h"
#include "resource.h"       // main symbols


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

/////////////////////////////////////////////////////////////////////////////
// CResourceViewBar

CPropertiesViewBar::CPropertiesViewBar()
{
}

CPropertiesViewBar::~CPropertiesViewBar()
{
}

BEGIN_MESSAGE_MAP(CPropertiesViewBar, CDockablePane)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_COMMAND(ID_SORTINGPROP, OnSortingprop)
	ON_UPDATE_COMMAND_UI(ID_SORTINGPROP, OnUpdateSortingprop)
	ON_COMMAND(ID_PROPERIES1, OnProperies1)
	ON_UPDATE_COMMAND_UI(ID_PROPERIES1, OnUpdateProperies1)
	ON_COMMAND(ID_PROPERIES2, OnProperies2)
	ON_UPDATE_COMMAND_UI(ID_PROPERIES2, OnUpdateProperies2)
	ON_COMMAND(ID_EXPAND, OnExpand)
	ON_UPDATE_COMMAND_UI(ID_EXPAND, OnUpdateExpand)
	ON_WM_SETFOCUS()
	ON_WM_SETTINGCHANGE()
	ON_REGISTERED_MESSAGE(AFX_WM_PROPERTY_CHANGED, OnPropertyChanged)
	ON_MESSAGE(WM_USER_INSERT_PROPERTY_VALUES, &CPropertiesViewBar::OnPropertyInsert)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CResourceViewBar message handlers

void CPropertiesViewBar::AdjustLayout()
{
	if (GetSafeHwnd() == NULL)
	{
		return;
	}

	CRect rectClient,rectCombo;
	GetClientRect(rectClient);

	m_wndObjectCombo.GetWindowRect(&rectCombo);

	int cyCmb = rectCombo.Size().cy;
	int cyTlb = m_wndToolBar.CalcFixedLayout(FALSE, TRUE).cy;

	m_wndObjectCombo.SetWindowPos(NULL, rectClient.left, rectClient.top, rectClient.Width(), 200, SWP_NOACTIVATE | SWP_NOZORDER);
	m_wndToolBar.SetWindowPos(NULL, rectClient.left, rectClient.top + cyCmb, rectClient.Width(), cyTlb, SWP_NOACTIVATE | SWP_NOZORDER);
	m_wndPropList.SetWindowPos(NULL, rectClient.left, rectClient.top + cyCmb + cyTlb, rectClient.Width(), rectClient.Height() -(cyCmb+cyTlb), SWP_NOACTIVATE | SWP_NOZORDER);
}

int CPropertiesViewBar::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDockablePane::OnCreate(lpCreateStruct) == -1)
		return -1;

	CRect rectDummy;
	rectDummy.SetRectEmpty();

	// Create combo:
	const DWORD dwViewStyle = WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST
		| WS_BORDER | CBS_SORT | WS_CLIPSIBLINGS | WS_CLIPCHILDREN;

	if (!m_wndObjectCombo.Create(dwViewStyle, rectDummy, this, 1))
	{
		TRACE0("Failed to create Properies Combo \n");
		return -1;      // fail to create
	}

		m_wndObjectCombo.AddString(_T("TOPOGRAPHICXGIS"));
		m_wndObjectCombo.SetCurSel(0);
	if (!m_wndPropList.Create(WS_VISIBLE | WS_CHILD, rectDummy, this, 2))
	{
		TRACE0("Failed to create Properies Grid \n");
		return -1;      // fail to create
	}

	InitPropList();

	m_wndToolBar.Create(this, AFX_DEFAULT_TOOLBAR_STYLE, IDR_PROPERTIES);
	m_wndToolBar.LoadToolBar(IDR_PROPERTIES, 0, 0, TRUE /* Is locked */);

	OnChangeVisualStyle();

	m_wndToolBar.SetPaneStyle(m_wndToolBar.GetPaneStyle() | CBRS_TOOLTIPS | CBRS_FLYBY);
	m_wndToolBar.SetPaneStyle(m_wndToolBar.GetPaneStyle() & ~(CBRS_GRIPPER | CBRS_SIZE_DYNAMIC | CBRS_BORDER_TOP | CBRS_BORDER_BOTTOM | CBRS_BORDER_LEFT | CBRS_BORDER_RIGHT));
	m_wndToolBar.SetOwner(this);

	// All commands will be routed via this control , not via the parent frame:
	m_wndToolBar.SetRouteCommandsViaFrame(FALSE);

	AdjustLayout();
	return 0;
}

void CPropertiesViewBar::OnSize(UINT nType, int cx, int cy)
{
	CDockablePane::OnSize(nType, cx, cy);
	AdjustLayout();
}

void CPropertiesViewBar::OnSortingprop()
{
	m_wndPropList.SetAlphabeticMode();
}

void CPropertiesViewBar::OnUpdateSortingprop(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_wndPropList.IsAlphabeticMode());
}

void CPropertiesViewBar::OnExpand()
{
	m_wndPropList.SetAlphabeticMode(FALSE);
}

void CPropertiesViewBar::OnUpdateExpand(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(!m_wndPropList.IsAlphabeticMode());
}

void CPropertiesViewBar::OnProperies1()
{
	// TODO: Add your command handler code here
}

void CPropertiesViewBar::OnUpdateProperies1(CCmdUI* /*pCmdUI*/)
{
	// TODO: Add your command update UI handler code here
}

void CPropertiesViewBar::OnProperies2()
{
	// TODO: Add your command handler code here
}

void CPropertiesViewBar::OnUpdateProperies2(CCmdUI* /*pCmdUI*/)
{
	// TODO: Add your command update UI handler code here
}

void CPropertiesViewBar::PopulatePropertyList(CPropValueArray& pva, int & i )
{
}

CMFCPropertyGridProperty* CPropertiesViewBar::AddSection(CString title)
{
	CMFCPropertyGridProperty* apGroup(new CMFCPropertyGridProperty(_T("")));
    apGroup->SetName(title);
    return apGroup;
}

 void CPropertiesViewBar::AddStringItem(CMFCPropertyGridProperty* section, CString name, CString value, CString Description, DWORD_PTR dword_ptr, bool editable)
      {
/*	     CMFCPropertyGridProperty* pProp = m_wndPropList.FindItemByData(dword_ptr);
	    if(pProp)
            {
                if(!value.IsEmpty())
                     pProp->SetValue(value);
                if(!Description.IsEmpty() & (pProp->GetDescription() != Description))
                           pProp->SetDescription(Description);
                if(!name.IsEmpty() & (pProp->GetName() != name))
                           pProp->SetDescription(Description);
            }
        else */
            {
      		CMFCPropertyGridProperty* pProp = new CMFCPropertyGridProperty(name, value, Description, (DWORD_PTR)dword_ptr);
            pProp->AllowEdit(editable);
            section->AddSubItem(pProp);

            }

      }
 void CPropertiesViewBar::AddCustomItem(CMFCPropertyGridProperty* section, CString name, CString value, CString Description, DWORD_PTR dword_ptr)
     {
    	const COleVariant varValue = value;
		CCustomDlgProp* pProp = new CCustomDlgProp(name, varValue, Description);
		section->AddSubItem(pProp);
 }
 void CPropertiesViewBar::AddTextItem(CMFCPropertyGridProperty* section, CString name, CString value, CString Description, DWORD_PTR dword_ptr, bool editable )
     {
            {
            CCEditProp* pProp = new CCEditProp(name, value, Description);
            pProp->AllowEdit(editable);
            section->AddSubItem(pProp);
            }
     }
 void CPropertiesViewBar::AddBoolItem(CMFCPropertyGridProperty* section, CString name, CString value, CString Description, DWORD_PTR dword_ptr, bool editable )
     {
      		CMFCPropertyGridProperty* pProp = new CMFCPropertyGridProperty(name, (_variant_t) false, Description, (DWORD_PTR)dword_ptr);
            pProp->AllowEdit(editable);
            section->AddSubItem(pProp);
     }
 void CPropertiesViewBar::AddOptionsItem(CMFCPropertyGridProperty* section, CString name, CString value, CString Description, CStringArray& Options, DWORD_PTR dword_ptr, bool editable )
     {
			CMFCPropertyGridProperty* pProp = new CMFCPropertyGridProperty(name, value, Description);
			for(int t = 0; t < Options.GetSize(); t++)
					pProp->AddOption(Options[t]);
           pProp->AllowEdit(editable);
           section->AddSubItem(pProp);
     }
 void CPropertiesViewBar::AddSpinCtrlItem(CMFCPropertyGridProperty* section, CString name, CString value, CString Description, int min, int max, DWORD_PTR dword_ptr, bool editable )
     {
     CMFCPropertyGridProperty* pProp = new CMFCPropertyGridProperty( name, (_variant_t) 150l, Description);
     pProp->EnableSpinControl(TRUE, min, max);
     pProp->AllowEdit(editable);
    section->AddSubItem(pProp);
     }
 void CPropertiesViewBar::AddFontItem(CMFCPropertyGridProperty* section)
     {
 	LOGFONT lf;
	CFont* font = CFont::FromHandle((HFONT) GetStockObject(DEFAULT_GUI_FONT));
	font->GetLogFont(&lf);

	lstrcpy(lf.lfFaceName, _T("Arial"));

    section->AddSubItem(new CMFCPropertyGridFontProperty(_T("Font"), lf, CF_EFFECTS | CF_SCREENFONTS, _T("Specifies the default font")));
    section->AddSubItem(new CMFCPropertyGridProperty(_T("Use System Font"), (_variant_t) true, _T("Specifies that the dialog uses MS Shell Dlg font")));
     }
 void CPropertiesViewBar::AddFolderItem(CMFCPropertyGridProperty* section, CString name, CString Description, CString folder, DWORD_PTR dword_ptr)
     {
      section->AddSubItem(new CMFCPropertyGridFileProperty(name, folder, 0, Description));
     }
 void CPropertiesViewBar::AddFileItem(CMFCPropertyGridProperty* section, CString name, CString Description, CString strFileName, CString defExt, CString filter, CString folder, DWORD_PTR dword_ptr)
     {
      if(filter.IsEmpty()) filter = _T("Text Files(*.txt)|*.txt|All Files(*.*)|*.*||");
      section->AddSubItem(new CMFCPropertyGridFileProperty(name, TRUE, strFileName, defExt, 0, filter));
     }
 void CPropertiesViewBar::AddColorItem(CMFCPropertyGridProperty* section, CString name, CString Description, DWORD_PTR dword_ptr)
     {
     CMFCPropertyGridColorProperty* pColorProp = new CMFCPropertyGridColorProperty(name, RGB(210, 192, 254), NULL, Description);
     pColorProp->EnableOtherButton(_T("Other..."));
     pColorProp->EnableAutomaticButton(_T("Default"), ::GetSysColor(COLOR_3DFACE));
     section->AddSubItem(pColorProp);
     }
 void CPropertiesViewBar::ValidateChanges(CMFCPropertyGridProperty* pGroup)
{
    std::auto_ptr<CMFCPropertyGridProperty> apGroup = (std::auto_ptr<CMFCPropertyGridProperty>)pGroup;
    apGroup->AdjustButtonRect();
    apGroup->AllowEdit();
    apGroup->Enable();
    apGroup->Show();
    apGroup->Redraw();
	m_wndPropList.AddProperty(apGroup.release());

}
 void CPropertiesViewBar::InsertNewItem(CString value, DWORD_PTR dword_ptr)
       {
	     CMFCPropertyGridProperty* pProp = m_wndPropList.FindItemByData(dword_ptr);
	    if(pProp)
            {
            if(!value.IsEmpty())
                 pProp->SetValue(value);
            }
       }
LRESULT CPropertiesViewBar::OnPropertyInsert (WPARAM wParam,LPARAM lParam)
    {
        
        LPTSTR valuelParam = (LPTSTR)(LPARAM)lParam; 
        CString sIndex(valuelParam);
        DWORD_PTR dword_ptr = (DWORD_PTR)s2i(sIndex);
        LPTSTR value = (LPTSTR)(WPARAM)wParam;
        CString Value(value); //BSTR bStr = Value.AllocSysString();
    	CMFCPropertyGridProperty* pProp = m_wndPropList.FindItemByData(dword_ptr);
	    if(pProp)
            {
            if(!(Value.IsEmpty()))
                {
                pProp->SetValue((_variant_t)Value);
                }
            }
        return 0;

    }

void CPropertiesViewBar::InitPropList()
{
	SetPropListFont();

	m_wndPropList.EnableHeaderCtrl();
	m_wndPropList.EnableDescriptionArea();
	m_wndPropList.SetVSDotNetLook();
	m_wndPropList.MarkModifiedProperties();
	m_wndPropList.RemoveAll();

}
void CPropertiesViewBar::UpdatePropertyList()
{
}

void CPropertiesViewBar::OnSetFocus(CWnd* pOldWnd)
{
	CDockablePane::OnSetFocus(pOldWnd);

	m_wndPropList.SetFocus();

}

void CPropertiesViewBar::OnSettingChange(UINT uFlags, LPCTSTR lpszSection)
{
	CDockablePane::OnSettingChange(uFlags, lpszSection);
	SetPropListFont();
}

void CPropertiesViewBar::SetPropListFont()
{
	::DeleteObject (m_fntPropList.Detach ());

	LOGFONT lf;
	afxGlobalData.fontRegular.GetLogFont (&lf);

	NONCLIENTMETRICS info;
	info.cbSize = sizeof(info);

	afxGlobalData.GetNonClientMetrics (info);

	lf.lfHeight = info.lfMenuFont.lfHeight;
	lf.lfWeight = info.lfMenuFont.lfWeight;
	lf.lfItalic = info.lfMenuFont.lfItalic;

	m_fntPropList.CreateFontIndirect (&lf);

	m_wndPropList.SetFont(&m_fntPropList);
	m_wndObjectCombo.SetFont(&m_fntPropList);
}

void CPropertiesViewBar::OnChangeVisualStyle()
{
	m_wndToolBar.CleanUpLockedImages();
	m_wndToolBar.LoadBitmap(theApp.m_bHiColorIcons ? IDB_PROP24 : IDR_PROPERTIES, 0, 0, TRUE /* Locked */);
}

LRESULT CPropertiesViewBar::OnPropertyChanged (WPARAM,LPARAM lParam)
{
	CMFCPropertyGridProperty* pProp = (CMFCPropertyGridProperty*) lParam;

    if(pProp->GetName() == _T("HTML Help Path"))
               theApp.GetHtmlHelpPath();
    else if(pProp->GetName() == _T("Document Folder"))
         theApp.m_docFolder = pProp->GetValue();
    else if(pProp->GetName() == _T("Working Folder"))
         theApp.m_workFolder = pProp->GetValue();
    else
    {
        COleVariant _VALUE(pProp->GetValue());
        theApp.PropertyMap[pProp->GetName()] = (LPCTSTR)_VALUE.bstrVal;
    }
	return 0;
}

CString CPropertiesViewBar::GetValue(CString name, DWORD_PTR dword_ptr)
{
	// TODO: Add your specialized code here and/or call the base class
	CMFCPropertyGridProperty* pProp = m_wndPropList.FindItemByData(dword_ptr);
	if (pProp)
	{

        if(name.IsEmpty())
            return pProp->GetParent()->GetName();
        return pProp->GetValue();
	}
    return _T("");
}
BOOL CPropertiesViewBar::OnCommand(WPARAM wParam, LPARAM lParam)
{
	// TODO: Add your specialized code here and/or call the base class

	return CDockablePane::OnCommand(wParam, lParam);
}
BOOL CPropertiesViewBar::IsDefined(DWORD_PTR dword_ptr)
      {
 	     CMFCPropertyGridProperty* pProp = m_wndPropList.FindItemByData(dword_ptr);
	    if(pProp)
            return true;
        return false;
   }
