// UsersDoc.h : interface of the CUsersDoc class
//


#pragma once

class CUsersDoc : public CRichEditDoc
{
protected: // create from serialization only
	CUsersDoc();
	DECLARE_DYNCREATE(CUsersDoc)

// Attributes
public:

// Operations
public:
	BOOL UpLoadFile(CString sFileName);

// Overrides
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
	virtual CRichEditCntrItem* CreateClientItem(REOBJECT* preo) const;

// Implementation
public:
	virtual ~CUsersDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnFileSavetoserver();
};


