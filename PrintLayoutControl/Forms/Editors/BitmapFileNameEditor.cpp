using namespace System;

#include "BitmapFileNameEditor.h"

using namespace System::Windows::Forms;
using namespace System::Windows::Forms::Design;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		void BitmapFileNameEditor::InitializeDialog(OpenFileDialog ^openFileDialog)
		{
			openFileDialog->CheckFileExists = false;
			openFileDialog->Filter = "Image (*.jpg, *.bmp, *.png)|*.jpg;*.bmp;*.png|All files (*.*)|*.*";
		}
	}
}
