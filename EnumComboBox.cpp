// This is a part of the Microsoft Foundation Classes C++ library.
// Copyright (C) Microsoft Corporation
// All rights reserved.
//
// This source code is only intended as a supplement to the
// Microsoft Foundation Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding the
// Microsoft Foundation Classes product.
//namespace TopoGraphicxGIS {

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "EnumComboBox.h"


using namespace System;
using namespace System::Runtime::InteropServices;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CnumComboBox
CEnumComboBox::CEnumComboBox()
{
}
CEnumComboBox::~CEnumComboBox()
{
}

BEGIN_MESSAGE_MAP(CEnumComboBox, CComboBox)
	ON_WM_CREATE()
END_MESSAGE_MAP()

int CEnumComboBox::AddNamesFromEnum(gcroot<System::Type^> myenum)
{
	System::Type^ enumList = myenum->GetType();
	if (!myenum->IsEnum)
		return 0;

	//System::Array^ names = myenum->GetEnumNames();
	System::Array^ names = Enum::GetNames(myenum);
	for (int i = 0; i < names->Length; i++)
	{
		Object^ o = names->GetValue(i);
	    IntPtr ptrToNativeString = Marshal::StringToHGlobalAnsi(o->ToString());
	    char* nativeString = static_cast<char*>(ptrToNativeString.ToPointer());//	System::Array^ names = System::Enum::GetNames(myenum);
		CString str(nativeString);
		AddString(str);
	}

	return names->Length;
}

int CEnumComboBox::AddItemsFromEnum(gcroot<System::Type^> myenum)
{
	System::Type^ enumList = myenum->GetType();
	
	//	if (!enumList->IsEnum)
	if (!myenum->IsEnum)
			return 0;
	Array^ items = System::Enum::GetValues(myenum);
	for(int i = 0; i < items->Length; i++)
	{
		Object^ o = items->GetValue(i);
		IntPtr ptrToNativeString = Marshal::StringToHGlobalAnsi(o->ToString());
		char* nativeString = static_cast<char*>(ptrToNativeString.ToPointer());
		CString str(nativeString);
		AddString(str);
	}

	return items->Length;
}

void CEnumComboBox::SetValue(gcroot<System::Type^> enumValue)
{
	Type^ underlyingType = System::Enum::GetUnderlyingType(enumValue);
	if (!underlyingType->IsEnum)
		return;

	//foreach(var item in Items)
	//{

		/*	var enumItem = item as ComboBoxEnumItem<T>;
		if (enumItem == null)
		{
		throw new InvalidCastException("ComboBoxEnumItem was expected");
		}
		if (enumItem.GetValue().Equals(value))
		{
		SelectedItem = item;
		break;
		}*/
	//}

}

int CEnumComboBox::GetValue(gcroot<System::Type^> enumValue)
{
//	System::Type^ enumList = TypeOf(Type);
//	if (enumList != enum)
//		return 0;
	int CurSel = GetCurSel();
	if ( CurSel == -1)
	{
		return 0;
	}

	return CurSel;
}



int CEnumComboBox::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CComboBox::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  Add your specialized creation code here

	return 0;
}
