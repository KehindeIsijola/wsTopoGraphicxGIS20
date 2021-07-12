#include "ScaleBarInfo.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		ScaleBarInfo::ScaleBarInfo()
		{

		}

		Color ScaleBarInfo::BackColor::get()
		{
			return _backColor;
		}

		void ScaleBarInfo::BackColor::set(Color value)
		{
			_backColor = value;
		}

		Color ScaleBarInfo::ForeColor::get()
		{
			return _foreColor;
		}

		void ScaleBarInfo::ForeColor::set(Color value)
		{
			_foreColor = value;
		}

		ScaleBarPositions ScaleBarInfo::Position::get()
		{
			return _position;
		}

		void ScaleBarInfo::Position::set(ScaleBarPositions value)
		{
			_position = value;
		}

		String ^ScaleBarInfo::Unit::get()
		{
			return _unit;
		}

		void ScaleBarInfo::Unit::set(String ^value)
		{
			_unit = value;
		}

		bool ScaleBarInfo::Visible::get()
		{
			return _visible;
		}

		void ScaleBarInfo::Visible::set(bool value)
		{
			_visible = value;
		}
	}
}
