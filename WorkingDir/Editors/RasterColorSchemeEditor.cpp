#include "RasterColorSchemeEditor.h"
#include "../RasterLayerDialog.h"

using namespace MapWindow::Drawing;
namespace MapWindow
{
	namespace Forms
	{

		std::any RasterColorSchemeEditor::EditValue(System::ComponentModel::ITypeDescriptorContext *context, IServiceProvider *provider, std::any value)
		{

			IRasterSymbolizer *rs = dynamic_cast<IRasterSymbolizer*>(value);
			if (rs == nullptr)
			{
				rs = new RasterSymbolizer();
			}


			IWindowsFormsEditorService *dialogProvider = static_cast<IWindowsFormsEditorService*>(provider->GetService(IWindowsFormsEditorService::typeid));

			IRasterLayer *parent = rs->ParentLayer;
			RasterLayerDialog *frm = new RasterLayerDialog(parent);
			dialogProvider->ShowDialog(frm);
			return parent->Symbolizer;
		}

		UITypeEditorEditStyle *RasterColorSchemeEditor::GetEditStyle(System::ComponentModel::ITypeDescriptorContext *context)
		{
			return UITypeEditorEditStyle::Modal;

		}
	}
}
