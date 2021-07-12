#include "OpenFileElement.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::ComponentModel;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		OpenFileElement::OpenFileElement()
		{

		}

		void OpenFileElement::InitializeComponent()
		{
			this->components = gcnew System::ComponentModel::Container();
			this->imlImages = gcnew System::Windows::Forms::ImageList(this->components);
			this->SuspendLayout();
			// 
			// imlImages
			// 
			this->imlImages->ColorDepth = System::Windows::Forms::ColorDepth::Depth32Bit;
			this->imlImages->ImageSize = gcnew System::Drawing::Size(16, 16);
			this->imlImages->TransparentColor = System::Drawing::Color::Transparent;
			// 
			// OpenFileElement
			// 
			this->Name = "OpenFileElement";
			this->Size = gcnew System::Drawing::Size(641, 440);
			this->ResumeLayout(false);

		}
	}
}
