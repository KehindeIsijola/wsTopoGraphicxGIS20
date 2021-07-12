#include "OpenFileEditor.h"

using namespace MapWindow;
using namespace MapWindow::Main;
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Forms
	{

		std::any OpenFileEditor::EditValue(System::ComponentModel::ITypeDescriptorContext *context, IServiceProvider *provider, std::any value)
		{

			OpenFileDialog *ofd = new OpenFileDialog();
			// change this once a DataProvider has been sorted out
			//ofd.Filter = "Binary Grids (*.bgd)";
			if (ofd->ShowDialog() != DialogResult::OK)
			{
				return nullptr;
			}
			return ofd->FileName;
		}

		UITypeEditorEditStyle *OpenFileEditor::GetEditStyle(System::ComponentModel::ITypeDescriptorContext *context)
		{

			return UITypeEditorEditStyle::Modal;
		}
	}
}
