// TopoPaditem.h : interface of the CEmbeddedItem class
//
// This is a part of the Microsoft Foundation Classes C++ library.
// Copyright (c) Microsoft Corporation.  All rights reserved.
//
// This source code is only intended as a supplement to the
// Microsoft Foundation Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding the
// Microsoft Foundation Classes product.


#ifndef __PADITEM_H__
#define __PADITEM_H__

class CTopoPadDoc;
class CTopoPadView;

class CEmbeddedItem : public COleServerItem
{
	DECLARE_DYNAMIC(CEmbeddedItem)

// Constructors
public:
	CEmbeddedItem(CTopoPadDoc* pContainerDoc);

// Attributes
	UINT m_nBeg, m_nEnd;
	CTopoPadDoc* GetDocument() const
		{ return (CTopoPadDoc*) COleServerItem::GetDocument(); }
	CTopoPadView* GetView() const;
	int m_EditLock;
	int m_ViewLock;//m_DocOpenWithPassWord
	int m_PrintLock;
	// To save file as text
	BOOL m_SaveAsText;
	// To save as encripted file
	BOOL m_SaveAsEncripted;

// Implementation
public:
	virtual BOOL OnDraw(CDC* pDC, CSize& rSize);
	virtual BOOL OnGetExtent(DVASPECT dwDrawAspect, CSize& rSize);

protected:
	virtual BOOL OnRenderFileData(LPFORMATETC lpFormatEtc, CFile* pFile);
	virtual void Serialize(CArchive& ar);   // overridden for document i/o

	void SaveToFile(CFile* pFile);
};

#endif  // __PADITEM_H__
