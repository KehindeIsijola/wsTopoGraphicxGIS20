#include "RasterColorSchemeEditor.h"
#include "../RasterLayerDialog.h"

using namespace System;
using namespace System::Drawing::Design;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::Windows::Forms::Design;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		Object ^RasterColorSchemeEditor::EditValue(System::ComponentModel::ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value)
		{

			IRasterSymbolizer ^rs = dynamic_cast<IRasterSymbolizer^>(value);
			if (rs == nullptr)
			{
				rs = gcnew RasterSymbolizer();
			}


			IWindowsFormsEditorService ^dialogProvider = safe_cast<IWindowsFormsEditorService^>(provider->GetService(IWindowsFormsEditorService::typeid));

			IRasterLayer ^parent = rs->ParentLayer;
			RasterLayerDialog ^frm = gcnew RasterLayerDialog(parent);
			dialogProvider->ShowDialog(frm);
			return parent->Symbolizer;
		}

		UITypeEditorEditStyle RasterColorSchemeEditor::GetEditStyle(System::ComponentModel::ITypeDescriptorContext ^context)
		{
			return UITypeEditorEditStyle::Modal;

		}
	}
}
