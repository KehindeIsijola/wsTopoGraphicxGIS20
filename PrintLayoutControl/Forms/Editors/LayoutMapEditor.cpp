#include "LayoutMapEditor.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing::Design;
using namespace System::Windows::Forms::Design;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Layout;
using namespace TopoGraphicxGIS::Layout::Elements;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		Object ^LayoutMapEditor::EditValue(ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value)
		{
			_dialogProvider = dynamic_cast<IWindowsFormsEditorService^>(provider->GetService(IWindowsFormsEditorService::typeid));
			LayoutScaleBar ^scaleBar = dynamic_cast<LayoutScaleBar^>(context->Instance);
			LayoutLegend ^legend = dynamic_cast<LayoutLegend^>(context->Instance);
			LayoutControl ^lc = nullptr;
			if (scaleBar != nullptr && scaleBar->LayoutControl != nullptr)
			{
				lc = scaleBar->LayoutControl;
			}
			else if (legend != nullptr && legend->LayoutControl != nullptr)
			{
				lc = legend->LayoutControl;
			}

			ListBox ^lb = gcnew ListBox();
			if (lc != nullptr)
			{
				for each (LayoutElement ^le in lc->LayoutElements.FindAll(AnonymousMethod1));
				{
					lb->Items->Add(le);
				}
				lb->SelectedItem = value;
			}
			else
			{
				return nullptr;
			}
			lb->SelectedValueChanged += gcnew System::EventHandler(this, &LayoutMapEditor::LbSelectedValueChanged);
			if (_dialogProvider != nullptr)
			{
				_dialogProvider->DropDownControl(lb);
			}
			return lb->SelectedItem;
		}

		void LayoutMapEditor::AnonymousMethod1(Object ^o)
		{
			(dynamic_cast<LayoutMap^>(o) != nullptr);
		}

		void LayoutMapEditor::LbSelectedValueChanged(Object ^sender, EventArgs ^e)
		{
			_dialogProvider->CloseDropDown();
		}

		UITypeEditorEditStyle LayoutMapEditor::GetEditStyle(ITypeDescriptorContext ^context)
		{
			return UITypeEditorEditStyle::DropDown;
		}

		bool LayoutMapEditor::IsDropDownResizable::get()
		{
			return false;
		}
	}
}
