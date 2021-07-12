// CntrItem.h : interface of the CRepCntrItem class
//

#pragma once

class CTopoPadDoc;
class CTopoPadView;

class CTopoPadCntrItem : public COleClientItem
{
	DECLARE_SERIAL(CTopoPadCntrItem)

// Constructors
public:
	CTopoPadCntrItem(CTopoPadDoc* pContainer = NULL);
		// Note: pContainer is allowed to be NULL to enable IMPLEMENT_SERIALIZE
		//  IMPLEMENT_SERIALIZE requires the class have a constructor with
		//  zero arguments.  Normally, OLE items are constructed with a
		//  non-NULL document pointer

// Attributes
public:
	CTopoPadDoc* GetDocument()
		{ return reinterpret_cast<CTopoPadDoc*>(COleClientItem::GetDocument()); }
	CTopoPadView* GetActiveView()
		{ return reinterpret_cast<CTopoPadView*>(COleClientItem::GetActiveView()); }

	public:
	virtual void OnChange(OLE_NOTIFICATION wNotification, DWORD dwParam);
	virtual void OnActivate();
	protected:
	virtual void OnGetItemPosition(CRect& rPosition);
	virtual void OnDeactivateUI(BOOL bUndoable);
	virtual BOOL OnChangeItemPosition(const CRect& rectPos);

// Implementation
public:
	~CTopoPadCntrItem();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
	virtual void Serialize(CArchive& ar);
};

