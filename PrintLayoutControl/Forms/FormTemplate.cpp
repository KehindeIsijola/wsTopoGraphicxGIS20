#include "FormTemplate.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Components;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		void $safeitemname$::InitializeComponent()
		{
			this->components = gcnew System::ComponentModel::Container();
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->Text = "FormTemplate";
		}

		$safeitemname$::$safeitemname$()
		{
			InitializeComponent();
		}

		void $safeitemname$::DisposeObject(bool disposing)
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
