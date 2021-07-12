// This is part of the Microsoft Foundation Classes C++ library.
// Copyright (c) Microsoft Corporation.  All rights reserved.
//
// This source code is only intended as a supplement to the
// Microsoft Foundation Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding the
// Microsoft Foundation Classes product.
//
// HomeieDoc.cpp : implementation of the CHomeieDoc class
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"

#include "homeieDoc.h"
#pragma warning(disable : 4005) /* Ignore warnings for types macro redefinition */

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CHomeieDoc

IMPLEMENT_DYNCREATE(CHomeieDoc, CDocument)

BEGIN_MESSAGE_MAP(CHomeieDoc, CDocument)
	//{{AFX_MSG_MAP(CHomeieDoc)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CHomeieDoc construction/destruction

CHomeieDoc::CHomeieDoc()
{
}

CHomeieDoc::~CHomeieDoc()
{
}

BOOL CHomeieDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}



/////////////////////////////////////////////////////////////////////////////
// CHomeieDoc serialization

void CHomeieDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: add storing code here
	}
	else
	{
		// TODO: add loading code here
	}
}

/////////////////////////////////////////////////////////////////////////////
// CHomeieDoc diagnostics

#ifdef _DEBUG
void CHomeieDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CHomeieDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CHomeieDoc commands
