#include "TopoGraphicxGIS.Components.$safeitemname$.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;
using namespace System::Collections::Generic;
using namespace System::Diagnostics;
using namespace System::Text;
using namespace TopoGraphicxGIS::PluginInterfaces;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		$safeitemname$::$safeitemname$()
		{

			InitializeComponent();
		}

		$safeitemname$::$safeitemname$(IContainer ^container)
		{
			container->Add(this);

			InitializeComponent();

		}

		void $safeitemname$::InitializeComponent()
		{
			components = gcnew System::ComponentModel::Container();
		}
	}
}
