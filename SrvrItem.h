
// SrvrItem.h : interface of the CdommySrvrItem class
//

#pragma once

class CTopoSrvrItem : public COleServerItem
{
	DECLARE_DYNAMIC(CTopoSrvrItem)

// Constructors
public:
	CTopoSrvrItem(CTopoGraphicxGISDoc* pContainerDoc);

// Attributes
	CTopoGraphicxGISDoc* GetDocument() const
		{ return reinterpret_cast<CTopoGraphicxGISDoc*>(COleServerItem::GetDocument()); }

// Overrides
	public:
	virtual BOOL OnDraw(CDC* pDC, CSize& rSize);
	virtual BOOL OnGetExtent(DVASPECT dwDrawAspect, CSize& rSize);

// Implementation
public:
	~CTopoSrvrItem();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	virtual void Serialize(CArchive& ar);   // overridden for document i/o
};

