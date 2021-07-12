#include "Extension.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace PluginInterfaces
	{

		Extension::Extension()
		{

		}

		void Extension::Activate()
		{
			OnActivate();
		}

		void Extension::Deactivate()
		{
			OnDeactivate();
		}

		bool Extension::IsEnabled::get()
		{
			return _enabled;
		}

		void Extension::IsEnabled::set(bool value)
		{
			_enabled = value;
		}

		void Extension::OnActivate()
		{
			_enabled = true;
		}

		void Extension::OnDeactivate()
		{
			_enabled = false;
		}
	}
}
