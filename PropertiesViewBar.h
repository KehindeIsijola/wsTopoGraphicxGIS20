// This is a part of the Microsoft Foundation Classes C++ library.
// Copyright (c) Microsoft Corporation.  All rights reserved.
//
// This source code is only intended as a supplement to the
// Microsoft Foundation Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding the
// Microsoft Foundation Classes product.

#pragma once
#include "tpms/tpms.h"//for trans.dll

class CPropertiesToolBar : public CMFCToolBar
{
public:
	virtual void OnUpdateCmdUI(CFrameWnd* /*pTarget*/, BOOL bDisableIfNoHndler)
	{
		CMFCToolBar::OnUpdateCmdUI((CFrameWnd*) GetOwner(), bDisableIfNoHndler);
	}

	virtual BOOL AllowShowOnList() const { return FALSE; }
};

class CPropertiesViewBar : public CDockablePane
{
// Construction
public:
	CPropertiesViewBar();

	void AdjustLayout();
	void UpdatePropertyList();
	void PopulatePropertyList(CPropValueArray& pva, int& i );
// Attributes
public:
	void SetVSDotNetLook(BOOL bSet)
	{
		m_wndPropList.SetVSDotNetLook(bSet);
		m_wndPropList.SetGroupNameFullWidth(bSet);
	}

	void OnChangeVisualStyle();

protected:
	CMFCPropertyGridCtrl m_wndPropList;
	CComboBox m_wndObjectCombo;
	CPropertiesToolBar m_wndToolBar;
	CFont m_fntPropList;

// Implementation
public:
	virtual ~CPropertiesViewBar();
	void InitPropList();

protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnSortingprop();
	afx_msg void OnUpdateSortingprop(CCmdUI* pCmdUI);
	afx_msg void OnProperies1();
	afx_msg void OnUpdateProperies1(CCmdUI* pCmdUI);
	afx_msg void OnProperies2();
	afx_msg void OnUpdateProperies2(CCmdUI* pCmdUI);
	afx_msg void OnExpand();
	afx_msg void OnUpdateExpand(CCmdUI* pCmdUI);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnSettingChange(UINT uFlags, LPCTSTR lpszSection);
	afx_msg LRESULT OnPropertyChanged (WPARAM,LPARAM);
	afx_msg LRESULT OnPropertyInsert (WPARAM,LPARAM);

	DECLARE_MESSAGE_MAP()

	void SetPropListFont();
public:
    CString GetValue(CString name, DWORD_PTR dword_ptr);
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
  // add items
  void static AddStringItem(CMFCPropertyGridProperty* section, CString name, CString value, CString Description, DWORD_PTR dword_ptr, bool editable = true);
  void static AddTextItem(CMFCPropertyGridProperty* section,  CString name, CString value, CString Description, DWORD_PTR dword_ptr, bool editable = true );
  void static AddOptionsItem(CMFCPropertyGridProperty* section, CString name, CString value, CString Description, CStringArray& Options, DWORD_PTR dword_ptr, bool editable = true );
  void static AddSpinCtrlItem(CMFCPropertyGridProperty* section, CString name, CString value, CString Description, int min, int max, DWORD_PTR dword_ptr, bool editable = true );
  void static AddFontItem(CMFCPropertyGridProperty* section);
  void static AddFolderItem(CMFCPropertyGridProperty* section, CString name, CString Description, CString folder, DWORD_PTR dword_ptr);
  void static AddFileItem(CMFCPropertyGridProperty* section, CString name, CString Description, CString strFileName, CString defExt, CString filter, CString folder, DWORD_PTR dword_ptr);
  void static AddBoolItem(CMFCPropertyGridProperty* section, CString name, CString value, CString Description, DWORD_PTR dword_ptr, bool editable = false );
  void static AddColorItem(CMFCPropertyGridProperty* section, CString name, CString Description, DWORD_PTR dword_ptr);  
  void static AddCustomItem(CMFCPropertyGridProperty* section, CString name, CString value, CString Description, DWORD_PTR dword_ptr );
  /*  
  void AddCustomItem(CMFCPropertyGridProperty*, string name, ICustomItem* pItem, bool editable = true, HITEM after = -1);
  void AddIntegerItem(CMFCPropertyGridProperty* section, string name, int value, string format = "", bool editable = true, bool undefined = false, HITEM after = -1);
  void AddDoubleItem(CMFCPropertyGridProperty* section, string name, double value, string format = "", bool editable = true, bool undefined = false, HITEM after = -1);
  void AddComboItem(CMFCPropertyGridProperty* section, string name, const vector<string>& values, int cur, bool editable = true, bool undefined = false, HITEM after = -1);
  void AddBoolItem(CMFCPropertyGridProperty* section, CString name, CString value, CString Description, bool editable, DWORD_PTR dword_ptr );
  void AddDateItem(CMFCPropertyGridProperty* section, string name, COleDateTime value, string format = "", bool editable = true, bool undefined = false, HITEM after = -1);
  void AddDateTimeItem(CMFCPropertyGridProperty* section, string name, COleDateTime value, string format = "", bool editable = true, bool undefined = false, HITEM after = -1);
  void AddFileItem(CMFCPropertyGridProperty* section, string name, string value, string filter = "", bool editable = true, HITEM after = -1);
  */
  // add a section
  static CMFCPropertyGridProperty*  AddSection(CString title);
  BOOL IsDefined(DWORD_PTR dword_ptr);
  CPropertiesViewBar* GetPropWnd()
      {
      return this;
      };
  void InsertNewItem(CString value, DWORD_PTR dword_ptr);
  void ResetContents();
  bool RemoveSection(CMFCPropertyGridProperty* hs);
//  bool RemoveItem(HITEM item);
  void ValidateChanges(CMFCPropertyGridProperty* apGroup);
  void ExpandAll(bool expand);
  void Expand(bool expand);

};

