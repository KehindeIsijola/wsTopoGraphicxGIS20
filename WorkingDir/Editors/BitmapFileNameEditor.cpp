#include "BitmapFileNameEditor.h"

namespace MapWindow
{
	namespace Forms
	{

		void BitmapFileNameEditor::InitializeDialog(OpenFileDialog *openFileDialog)
		{
			openFileDialog->CheckFileExists = false;
			openFileDialog->Filter = L"Image (*.jpg, *.bmp, *.png)|*.jpg;*.bmp;*.png|All files (*.*)|*.*";
		}
	}
}
