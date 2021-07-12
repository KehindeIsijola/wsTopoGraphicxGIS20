#include "LayoutMapEditor.h"

using namespace MapWindow::Layout;
using namespace MapWindow::Layout::Elements;
namespace MapWindow
{
	namespace Forms
	{

		std::any LayoutMapEditor::EditValue(ITypeDescriptorContext *context, IServiceProvider *provider, std::any value)
		{
			_dialogProvider = dynamic_cast<IWindowsFormsEditorService*>(provider->GetService(IWindowsFormsEditorService::typeid));
			LayoutScaleBar *scaleBar = dynamic_cast<LayoutScaleBar*>(context->Instance);
			LayoutLegend *legend = dynamic_cast<LayoutLegend*>(context->Instance);
			LayoutControl *lc = nullptr;
			if (scaleBar != nullptr && scaleBar->LayoutControl != nullptr)
			{
				lc = scaleBar->LayoutControl;
			}
			else if (legend != nullptr && legend->LayoutControl != nullptr)
			{
				lc = legend->LayoutControl;
			}

			ListBox *lb = new ListBox();
			if (lc != nullptr)
			{
				for (LayoutElement *le : lc->LayoutElements.FindAll([&] (std::any o)
				{
					(dynamic_cast<LayoutMap*>(o) != nullptr);
				}))
				{
					lb->Items->Add(le);
				}
				lb->SelectedItem = value;
			}
			else
			{
				return nullptr;
			}
			lb->SelectedValueChanged += LbSelectedValueChanged;
			if (_dialogProvider != nullptr)
			{
				_dialogProvider->DropDownControl(lb);
			}
			return lb->SelectedItem;
		}

		void LayoutMapEditor::LbSelectedValueChanged(std::any sender, EventArgs *e)
		{
			_dialogProvider->CloseDropDown();
		}

		UITypeEditorEditStyle *LayoutMapEditor::GetEditStyle(ITypeDescriptorContext *context)
		{
			return UITypeEditorEditStyle::DropDown;
		}

		bool LayoutMapEditor::getIsDropDownResizable() const
		{
			return false;
		}
	}
}
