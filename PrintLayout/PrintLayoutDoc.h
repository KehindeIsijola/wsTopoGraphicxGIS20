// This MFC Samples source code demonstrates using MFC Microsoft Office Fluent User Interface
// (the "Fluent UI") and is provided only as referential material to supplement the
// Microsoft Foundation Classes Reference and related electronic documentation
// included with the MFC C++ library software.
// License terms to copy, use or distribute the Fluent UI are available separately.
// To learn more about our Fluent UI licensing program, please visit
// https://go.microsoft.com/fwlink/?LinkId=238214.
//
// Copyright (C) Microsoft Corporation
// All rights reserved.

// PrintLayoutDoc.h : interface of the CPrintLayoutDoc class
//


#pragma once

#include "drawobj.h"
//#include "summinfo.h"

class CPrintLayoutView;

class CPrintLayoutDoc : public COleDocument
{
protected: // create from serialization only
	CPrintLayoutDoc() noexcept;
	DECLARE_DYNCREATE(CPrintLayoutDoc)

// Attributes
public:

// Operations
public:

// Overrides
public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
#ifdef SHARED_HANDLERS
	virtual void InitializeSearchContent();
	virtual void OnDrawThumbnail(CDC& dc, LPRECT lprcBounds);
#endif // SHARED_HANDLERS

// Implementation
public:
	virtual ~CPrintLayoutDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()

#ifdef SHARED_HANDLERS
	// Helper function that sets search content for a Search Handler
	void SetSearchContent(const CString& value);
#endif // SHARED_HANDLERS
public:

	CDrawObjList* GetObjects() { return &m_objects; }
	const CSize& GetSize() const { return m_size; }
	void ComputePageSize();
	int GetMapMode() const { return m_nMapMode; }
	COLORREF GetPaperColor() const { return m_paperColor; }
	//	CSummInfo *m_pSummInfo;
	bool m_DrawingSelection;
	void Init(LPCTSTR lpszPathName);

	BOOL CanDeactivateInplace() const
	{
		return m_bCanDeactivateInplace;
	}

	// Operations
	CDrawObj* ObjectAt(const CPoint& point);
	void Draw(CDC* pDC, CPrintLayoutView* pView);
	// ------ Draw called for live icon and Win7 taskbar thumbnails
	void Draw(CDC* pDC);
	void FixUpObjectPositions();
	CRect m_rectDocumentBounds;
	// ------
	int m_nMapMode;

	void Add(CDrawObj* pObj);
	void Remove(CDrawObj* pObj);

	void SetPreviewColor(COLORREF clr);

#ifdef SHARED_HANDLERS
	/*
	// Search support
	virtual void InitializeSearchContent();

	// Set properties for search
	void SetTitle(const CString& value);
	void SetAuthor(const CString& value);
	void SetCompany(const CString& value);
	void SetComment(const CString& value);
	void SetCopyright(const CString& value);
	void SetKeywords(const CString& value);
	void SetLastAuthor(const CString& value);
	void SetSearchContents(const CString& value);
*/
#endif
	// Implementation

protected:
	virtual BOOL OnOpenDocument(LPCTSTR lpszPathName);
	virtual BOOL OnSaveDocument(LPCTSTR lpszPathName);
	virtual BOOL CanCloseFrame(CFrameWnd* pFrame);
	virtual void OnUnloadHandler();

	BOOL m_bCanDeactivateInplace;

	CDrawObjList m_objects;
	CSize m_size;
	COLORREF m_paperColor;
	COLORREF m_paperColorLast;

protected:
	//{{AFX_MSG(CDrawDoc)
	afx_msg void OnViewPaperColor();
	afx_msg void OnFileSummaryInfo();

};
