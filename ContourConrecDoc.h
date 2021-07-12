#if !defined(AFX_CONTOURCONRECDOC_H__A90EE96B_170B_47C4_A3FF_70AFF5747013__INCLUDED_)
#define AFX_CONTOURCONRECDOC_H__A90EE96B_170B_47C4_A3FF_70AFF5747013__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ContourConrecDoc.h : header file
//

#include "InputReader.h"

/////////////////////////////////////////////////////////////////////////////
// CContourDoc document
class CContourConrevView;

class CContourConrecDoc : public CDocument
{
protected:
	CContourConrecDoc();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CContourConrecDoc)

// Attributes
public:
	CPoint m_point1;
	CPoint m_point2;
	InputReader m_ir;
	CString thisDocFilePath;
	// Operations
public:
	void Init(LPCTSTR lpszPathName);
	const CSize& GetSize() const { return m_size; }
	void ComputePageSize();
	int GetMapMode() const { return m_nMapMode; }
	COLORREF GetPaperColor() const { return m_paperColor; }
	CRect m_rectDocumentBounds;
	int _max_x;
	int _min_x;
	int _max_y;
	int _min_y;
	int _rub;
	int _cub;
	CString _myFile;
	CContourMap* map;
	void Draw(CDC* pDC);

	void Draw(CDC* pDC, CContourConrecView* pView);
	afx_msg void OnViewPaperColor();
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CContourConrecDoc)
	public:
	virtual void Serialize(CArchive& ar);   // overridden for document i/o
	protected:
	virtual BOOL OnNewDocument();
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CContourConrecDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
protected:
	CSize m_size;
	int m_nMapMode;
	COLORREF m_paperColor;
	COLORREF m_paperColorLast;
	//{{AFX_MSG(CContourConrecDoc)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CONTOURDOC_H__A90EE96B_170B_47C4_A3FF_70AFF5747013__INCLUDED_)
