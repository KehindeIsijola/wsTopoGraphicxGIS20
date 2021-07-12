#pragma once
namespace TopoGraphicxGIS {
	
template<typename T, CComboBox box> class CComboBoxHelper(T*, CComboBox box)
{
public:
	CComboBoxHelper<T>(CComboBox box);

	int AddNamesFromEnum<T>(CComboBox box);
	int AddItemsFromEnum<T>(T*, CComboBox box);
	void SetValue<T>(T*, CComboBox box);
	T* GetValue(T*, CComboBox box);
};

}