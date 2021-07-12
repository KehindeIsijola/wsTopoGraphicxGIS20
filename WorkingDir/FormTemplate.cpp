#include "FormTemplate.h"

using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Components;
namespace MapWindow
{
	namespace Forms
	{

		void $safeitemname$::InitializeComponent()
		{
			this->components = new System::ComponentModel::Container();
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->Text = L"FormTemplate";
		}

		$safeitemname$::$safeitemname$()
		{
			InitializeComponent();
		}

		void $safeitemname$::Dispose(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}
	}
}
