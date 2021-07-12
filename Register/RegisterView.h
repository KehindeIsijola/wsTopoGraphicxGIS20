// RegisterView.h : interface of the CRegisterView class
//
#include "Resource.h"
#include "afxwin.h"
#include "afxcmn.h"
#include "..\MainFrm.h"
#include "..\TopoGraphicxGIS.h"
#include "afxcoll.h"

#ifdef CREG_IMPL
   #define CLASS_DECL_CREG   __declspec(dllexport)
#else
	#define CLASS_DECL_CREG   __declspec(dllimport)
#endif

#pragma once

class CRegisterSet;

class CLASS_DECL_CREG CRegisterView : public CRecordView
{
protected: // create from serialization only
	CRegisterView();
	DECLARE_DYNCREATE(CRegisterView)

public:
	enum{ IDD = IDD_DBACCESS_DLG };
	CRegisterSet* m_pSet;

// Attributes
public:
	CRegisterDoc* GetDocument() const;

// Operations
public:

// Overrides
	public:
	virtual CRecordset* OnGetRecordset();
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnInitialUpdate(); // called first time after construct
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);

// Implementation
public:
	virtual ~CRegisterView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
			// override of onmove
virtual BOOL OnMove(UINT nIDMoveCommand);	// Over-riden OnMove member function
private:
	// array for selected rows
	CWordArray m_RowSel;
	CWordArray m_ColSel;
public:
	// point id control
	CEdit m_PointIdCtrl;
	CEdit m_EastingCtrl;
	CEdit m_NorthingCtrl;
	CEdit m_HeightCtrl;
	CEdit m_LocationCtrl;
	CEdit m_NotesCtrl;
	// list control for recordset
	CListCtrl m_dbListCtrl;
	// Point id
	CString m_PointId;
	// easting string
	CString m_Easting;
	// northing string
	CString m_Northing;
	// height string
	CString m_Height;
	// location string
	CString m_Location;
	// notes string
	CString m_Notes;
	CTopoGraphicxGISApp* m_pApp;// application object
	CMainFrame* m_pWnd;//main window object
	CRegisterDoc* m_pDoc;// Document Object
	// function to insert item to list
	int cInHd(CListCtrl& table, long col);
	void DrawRow(CDC* pDC, CListCtrl& table, CWordArray& RowSel, long row);
	void PageFooter(CDC* pDC, CPrintInfo* pInfo, CDocument* pDoc, CStringArray& sArray);
	void PageHeader(CDC* pDC, CPrintInfo* pInfo, CDocument* pDoc, CStringArray& sArray);
	void TablePrint(CListCtrl& table, CDC* pDC, CPrintInfo* pInfo, 
								  CWordArray& ColsToPrint, CDocument* pDoc, CStringArray& sArray);
	void InsertOneItem(CString PointId, CString Easting, CString Northing, CString Height, CString Location, CString Notes);
	afx_msg void OnNMReturnListRecordset(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnColumnclickListRecordset(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRclickListRecordset(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnEnChangeEditPid();
	afx_msg void OnEnChangeEditEast();
	afx_msg void OnEnChangeEditNorth();
	afx_msg void OnEnChangeEditHt();
	afx_msg void OnEnChangeEditLocation();
	afx_msg void OnEnChangeEditNote();
	afx_msg void OnButtonHelp();
	afx_msg void OnButtonAdd();
	afx_msg void OnButtonUpdate();
	afx_msg void OnButtonDelete();
	afx_msg void OnButtonRefresh();
	afx_msg void OnButtonClose();
	afx_msg BOOL OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct);
	afx_msg void OnEditFind();
	afx_msg void OnEditFindandreplace();
	afx_msg void OnToolsCalculator();
	afx_msg void OnRecordSelectrecord();
	afx_msg void OnUpdateRecordSelectrecord(CCmdUI *pCmdUI);
	afx_msg void OnUpdateEditFind(CCmdUI *pCmdUI);
	afx_msg void OnUpdateEditFindandreplace(CCmdUI *pCmdUI);
	afx_msg void OnHelpHelpregister();
	afx_msg void OnSettingsDocaccess();
public:
	afx_msg void OnNewbookmark();
	afx_msg void OnUpdateNewbookmark(CCmdUI *pCmdUI);
	afx_msg void OnFirstbookmark();
	afx_msg void OnUpdateFirstbookmark(CCmdUI *pCmdUI);
	afx_msg void OnLastbookmark();
	afx_msg void OnUpdateLastbookmark(CCmdUI *pCmdUI);
	afx_msg void OnNextbookmark();
	afx_msg void OnUpdateNextbookmark(CCmdUI *pCmdUI);
	afx_msg void OnPreviousbookmark();
	afx_msg void OnUpdatePreviousbookmark(CCmdUI *pCmdUI);
	afx_msg void OnClearbookmark();
	afx_msg void OnUpdateClearbookmark(CCmdUI *pCmdUI);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnUpdateFilePrint(CCmdUI *pCmdUI);
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in RegisterView.cpp
inline CRegisterDoc* CRegisterView::GetDocument() const
   { return reinterpret_cast<CRegisterDoc*>(m_pDocument); }
#endif

