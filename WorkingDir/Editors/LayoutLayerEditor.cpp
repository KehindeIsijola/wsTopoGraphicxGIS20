#include "LayoutLayerEditor.h"

using namespace MapWindow::Layout;
using namespace MapWindow::Layout::Elements;
namespace MapWindow
{
	namespace Forms
	{

		std::any LayoutLayerEditor::EditValue(ITypeDescriptorContext *context, IServiceProvider *provider, std::any value)
		{
			_dialogProvider = dynamic_cast<IWindowsFormsEditorService*>(provider->GetService(IWindowsFormsEditorService::typeid));
			std::vector<int> layerList;
			LayoutLegend *legend = dynamic_cast<LayoutLegend*>(context->Instance);
			LayoutMap *map = nullptr;
			if (legend != nullptr)
			{
				map = legend->Map;
			}
			if (map == nullptr)
			{
				return layerList;
			}

			CheckedListBox *lb = new CheckedListBox();

			std::vector<int> originalList = dynamic_cast<std::vector<int>*>(value);
			if (originalList.size() > 0)
			{
				for (int i = map->MapControl.Layers->Count - 1; i >= 0 ; i--)
				{
					lb->Items->Add(map->MapControl.Layers[i].LegendText, std::find(originalList.begin(), originalList.end(), i) != originalList.end());
				}
			}

			_dialogProvider->DropDownControl(lb);

			for (int i = 0; i < lb->Items->Count; i++)
			{
				if (lb->GetItemChecked(i))
				{
					layerList.push_back(lb->Items->Count - 1 - i);
				}
			}

			return layerList;
		}

		UITypeEditorEditStyle *LayoutLayerEditor::GetEditStyle(ITypeDescriptorContext *context)
		{
			return UITypeEditorEditStyle::DropDown;
		}

		bool LayoutLayerEditor::getIsDropDownResizable() const
		{
			return false;
		}
	}
}
