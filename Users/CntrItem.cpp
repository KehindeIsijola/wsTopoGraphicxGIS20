// CntrItem.cpp : implementation of the CUsersCntrItem class
//

#include "stdafx.h"
#include "Users.h"

#include "UsersDoc.h"
#include "UsersView.h"
#include "CntrItem.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CUsersCntrItem implementation

IMPLEMENT_SERIAL(CUsersCntrItem, CRichEditCntrItem, 0)

CUsersCntrItem::CUsersCntrItem(REOBJECT* preo, CUsersDoc* pContainer)
	: CRichEditCntrItem(preo, pContainer)
{
	// TODO: add one-time construction code here
}

CUsersCntrItem::~CUsersCntrItem()
{
	// TODO: add cleanup code here
}


// CUsersCntrItem diagnostics

#ifdef _DEBUG
void CUsersCntrItem::AssertValid() const
{
	CRichEditCntrItem::AssertValid();
}

void CUsersCntrItem::Dump(CDumpContext& dc) const
{
	CRichEditCntrItem::Dump(dc);
}
#endif

