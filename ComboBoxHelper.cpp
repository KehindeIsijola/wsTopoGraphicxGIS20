namespace TopoGraphicxGIS {

#include "stdafx.h"
#include "ComboBoxHelper.h"

using namespace System;
using namespace std;

template<typename T, CComboBox box>
inline CComboBoxHelper<T, box>::CComboBoxHelper(CComboBox box)
{
}


template<typename T, CComboBox box>
void TopoGraphicxGIS::CComboBoxHelper<T, box>::SetValue(CComboBox box)
{
}

template<typename T, CComboBox box>
T TopoGraphicxGIS::CComboBoxHelper<T, box>::GetValue(CComboBox box)
{
	Type enumList = typeof(T);
	if (!enumList.IsEnum) return 0;
		//throw new InvalidOperationException("Object is not an Enum.");

	Array enums = Enum.GetValues(enumList);
	int index = Array.IndexOf(enums, currentlySelectedEnum);
	index = (((index == 0) ? enums.Length : index) - 1);
	return (Enum)enums.GetValue(index);
}

template<typename T, CComboBox box>
int TopoGraphicxGIS::CComboBoxHelper<T, box>::AddItemsFromEnum(CComboBox box)
{
	System::Type^ enumList = TypeOf(T);
	if (enumList != enum)
		return 0;
	System::string[] items = Enum->GetNames(enumList);

	foreach(string^ item in items)
	{
		box.Items.Add(item->ToString());
	}

	return items->Count();
}

template<typename T, CComboBox box>
int TopoGraphicxGIS::CComboBoxHelper<T, box>::AddNamesFromEnum(CComboBox box)
{
	System::Type^ enumList = TypeOf(T);
	if (enumList != enum)
		return 0;
	System::string[] items = Enum->GetNames(enumList);

	foreach(string item in items)
	{
		box.Items.Add(item);
	}

	return items->Count;
}
}