// CntrItem.h : interface of the CUsersCntrItem class
//

#pragma once

class CUsersDoc;
class CUsersView;

class CUsersCntrItem : public CRichEditCntrItem
{
	DECLARE_SERIAL(CUsersCntrItem)

// Constructors
public:
	CUsersCntrItem(REOBJECT* preo = NULL, CUsersDoc* pContainer = NULL);
		// Note: pContainer is allowed to be NULL to enable IMPLEMENT_SERIALIZE
		//  IMPLEMENT_SERIALIZE requires the class have a constructor with
		//  zero arguments.  Normally, OLE items are constructed with a
		//  non-NULL document pointer

// Attributes
public:
	CUsersDoc* GetDocument()
		{ return reinterpret_cast<CUsersDoc*>(CRichEditCntrItem::GetDocument()); }
	CUsersView* GetActiveView()
		{ return reinterpret_cast<CUsersView*>(CRichEditCntrItem::GetActiveView()); }

	public:
	protected:

// Implementation
public:
	~CUsersCntrItem();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
};

