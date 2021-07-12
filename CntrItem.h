
// CntrItem.h : interface of the CTopoCntrItem class
//

#pragma once

class CTopoGraphicxGISDoc;
class CTopoGraphicxGISView;

class CTopoCntrItem : public COleClientItem
{
	DECLARE_SERIAL(CTopoCntrItem)

// Constructors
public:
	CTopoCntrItem(CTopoGraphicxGISDoc* pContainer = NULL);
		// Note: pContainer is allowed to be NULL to enable IMPLEMENT_SERIALIZE
		//  IMPLEMENT_SERIALIZE requires the class have a constructor with
		//  zero arguments.  Normally, OLE items are constructed with a
		//  non-NULL document pointer

// Attributes
public:
	CTopoGraphicxGISDoc* GetDocument()
		{ return reinterpret_cast<CTopoGraphicxGISDoc*>(COleClientItem::GetDocument()); }
	CTopoGraphicxGISView* GetActiveView()
		{ return reinterpret_cast<CTopoGraphicxGISView*>(COleClientItem::GetActiveView()); }

public:
	virtual void OnChange(OLE_NOTIFICATION wNotification, DWORD dwParam);
	virtual void OnActivate();

protected:
	virtual void OnGetItemPosition(CRect& rPosition);
	virtual void OnDeactivateUI(BOOL bUndoable);
	virtual BOOL OnChangeItemPosition(const CRect& rectPos);
	virtual BOOL OnShowControlBars(CFrameWnd* pFrameWnd, BOOL bShow);
	virtual BOOL CanActivate();

// Implementation
public:
	~CTopoCntrItem();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
	virtual void Serialize(CArchive& ar);
};

