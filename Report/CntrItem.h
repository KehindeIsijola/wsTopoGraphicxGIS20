// CntrItem.h : interface of the CRepCntrItem class
//

#pragma once

class CRepDoc;
class CRepView;

class CRepCntrItem : public COleClientItem
{
	DECLARE_SERIAL(CRepCntrItem)

// Constructors
public:
	CRepCntrItem(CRepDoc* pContainer = NULL);
		// Note: pContainer is allowed to be NULL to enable IMPLEMENT_SERIALIZE
		//  IMPLEMENT_SERIALIZE requires the class have a constructor with
		//  zero arguments.  Normally, OLE items are constructed with a
		//  non-NULL document pointer

// Attributes
public:
	CRepDoc* GetDocument()
		{ return reinterpret_cast<CRepDoc*>(COleClientItem::GetDocument()); }
	CRepView* GetActiveView()
		{ return reinterpret_cast<CRepView*>(COleClientItem::GetActiveView()); }

	public:
	virtual void OnChange(OLE_NOTIFICATION wNotification, DWORD dwParam);
	virtual void OnActivate();
	protected:
	virtual void OnGetItemPosition(CRect& rPosition);
	virtual void OnDeactivateUI(BOOL bUndoable);
	virtual BOOL OnChangeItemPosition(const CRect& rectPos);

// Implementation
public:
	~CRepCntrItem();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
	virtual void Serialize(CArchive& ar);
};

