#pragma once


// CRepDoc document

class CRepDoc : public COleDocument
{
	DECLARE_DYNCREATE(CRepDoc)

public:
	CRepDoc();
	virtual ~CRepDoc();
	virtual void Serialize(CArchive& ar);   // overridden for document i/o
	virtual void DeleteContents();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
	int m_EditLock;
	int m_ViewLock;//m_DocOpenWithPassWord
	int m_PrintLock;
	// To save file as text
	BOOL m_SaveAsText;
	// To save as encripted file
	BOOL m_SaveAsEncripted;

protected:
	virtual BOOL OnNewDocument();

	DECLARE_MESSAGE_MAP()
};
