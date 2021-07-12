#include "OpenFileEditor.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::Drawing::Design;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		Object ^OpenFileEditor::EditValue(System::ComponentModel::ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value)
		{

			OpenFileDialog ^ofd = gcnew OpenFileDialog();
			// change this once a DataProvider has been sorted out
			//ofd.Filter = "Binary Grids (*.bgd)";
			if (ofd->ShowDialog() != DialogResult::OK)
			{
				return nullptr;
			}
			return ofd->FileName;
		}

		UITypeEditorEditStyle OpenFileEditor::GetEditStyle(System::ComponentModel::ITypeDescriptorContext ^context)
		{

			return UITypeEditorEditStyle::Modal;
		}
	}
}
