// This is a part of the Microsoft Foundation Classes C++ library.
// Copyright (c) Microsoft Corporation.  All rights reserved.
//
// This source code is only intended as a supplement to the
// Microsoft Foundation Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding the
// Microsoft Foundation Classes product.

#pragma once
#include "tpms\point3d.h"

/////////////////////////////////////////////////////////////////////////////
// CInputList window

class CInputEdit : public CEdit
{
// Construction
public:
	CInputEdit(CWnd* pParent=NULL);

// Implementation
public:
	virtual ~CInputEdit();

protected:
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg void OnEditCut();
	afx_msg void OnUpdateEditCut(CCmdUI *pCmdUI);
	afx_msg void OnEditCopy();
	afx_msg void OnUpdateEditCopy(CCmdUI *pCmdUI);
	afx_msg void OnEditDelete();
	afx_msg void OnUpdateEditDelete(CCmdUI *pCmdUI);
	afx_msg void OnEditClear();
	afx_msg void OnUpdateEditClear(CCmdUI *pCmdUI);
	afx_msg void OnEditRedo();
	afx_msg void OnUpdateEditRedo(CCmdUI *pCmdUI);
	afx_msg void OnEditUndo();
	afx_msg void OnUpdateEditUndo(CCmdUI *pCmdUI);
	afx_msg void OnEditPaste();
	afx_msg void OnUpdateEditPaste(CCmdUI *pCmdUI);
	void SaveUndoText();
	CString m_strWindowTextUndo;
	CString m_InputString;
	BOOL CheckInput();
	afx_msg void OnPopupConversion();
	afx_msg void OnInputGotoError();
	BOOL m_bDblClkOnItem;
	DECLARE_MESSAGE_MAP()
	int m_nStartChar;
	int m_nEndChar;
	void deleteChar();
	int CountEditChars();
	void DisplayCaret();
	bool m_bCanUndo;
	CFont* m_oldFont;
	CFont* m_font;
public:
	afx_msg void OnViewInput();
	afx_msg void OnLbnDblclk();
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
//	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnPopupGotorow();
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnPopupSave();
	afx_msg void OnPopupOpen();
	afx_msg void OnPopupTextfont();
	void OnPurge();
	int m_NoOfInput;
	BOOL Create(CWnd* pOldWnd);
	CString GetCurrentText();
	void AddString(CString str);
	CStringArray m_Responses;
	CStringArray m_Prompts;
	CArray<CPoint3d, CPoint3d> m_xy;
	int m_nPrompts;
	int m_nTotalPrompts;
	CString m_str;
	void AddPoints();
	void EditInput();
	void EditSpaceInput();
	void EditFirstInput();
	int m_previousTextLength;
	int m_currentIndex;
	int m_pIndex;
	int m_nProjectionType;
	int m_nGeometryType;
//	COLORREF m_MapForeColor;
//	int m_nComas;
	double * m_pExValues;
	UINT m_RMsg;
	UINT m_RMsg2;
	UINT m_fromControl;
	CWnd* m_pfroWnd;
};

class CInputViewBar : public CDockablePane
{
// Construction
public:
	CInputViewBar();
	void UpdateFonts();
	void GetInput(CStringArray& prompts, int * code, UINT rmsg2, CWnd* pfroWnd, int NoofInput =-1, double* oldValues = NULL);
//	void SetPrompt(CString& prompts, UINT rmsg, UINT rmsg2, CWnd* pfroWnd);

// Attributes
	int m_CurrentRow;
	CInputEdit m_wndInput;
	CDateTimeCtrl	m_DtInputCtrl;
	CComboBox	m_CtrlInputItem;
	CTime	m_DtInputValue;
	BOOL m_bOpenCombo;
	BOOL m_bOpenDTP;
	int m_nSize;
	BOOL m_b1stItem;
	int m_linelength;
	CString m_Prompts;
	CString m_DefaultEntry;
	CStringArray m_Responses;

protected:
	void AdjusrHorzScroll(CEdit& wndEditBox);
	void GetPrompt();

// Implementation
public:
//	void FillInputWindow(CEdit* sa);
	virtual ~CInputViewBar();

	afx_msg LRESULT OnConversionGraphic(WPARAM wParam, LPARAM lParam);
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnPaint();
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg LRESULT OnReadTime(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnReadCombo(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnPurge(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnGetResponse(WPARAM wParam, LPARAM lParam);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
};

