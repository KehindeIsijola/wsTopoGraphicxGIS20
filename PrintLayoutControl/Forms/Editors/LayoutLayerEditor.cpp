#include "LayoutLayerEditor.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing::Design;
using namespace System::Windows::Forms;
using namespace System::Windows::Forms::Design;
using namespace TopoGraphicxGIS::Layout;
using namespace TopoGraphicxGIS::Layout::Elements;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		Object ^LayoutLayerEditor::EditValue(ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value)
		{
			_dialogProvider = dynamic_cast<IWindowsFormsEditorService^>(provider->GetService(IWindowsFormsEditorService::typeid));
			List<int> ^layerList = gcnew List<int>();
			LayoutLegend ^legend = dynamic_cast<LayoutLegend^>(context->Instance);
			LayoutMap ^map = nullptr;
			if (legend != nullptr)
			{
				map = legend->Map;
			}
			if (map == nullptr)
			{
				return layerList;
			}

			CheckedListBox ^lb = gcnew CheckedListBox();

			List<int> ^originalList = dynamic_cast<List<int>^>(value);
			if (originalList != nullptr)
			{
				for (int i = map->MapControl.Layers->Count - 1; i >= 0 ; i--)
				{
					lb->Items->Add(map->MapControl.Layers[i].LegendText, originalList->Contains(i));
				}
			}

			_dialogProvider->DropDownControl(lb);

			for (int i = 0; i < lb->Items->Count; i++)
			{
				if (lb->GetItemChecked(i))
				{
					layerList->Add(lb->Items->Count - 1 - i);
				}
			}

			return layerList;
		}

		UITypeEditorEditStyle LayoutLayerEditor::GetEditStyle(ITypeDescriptorContext ^context)
		{
			return UITypeEditorEditStyle::DropDown;
		}

		bool LayoutLayerEditor::IsDropDownResizable::get()
		{
			return false;
		}
	}
}
