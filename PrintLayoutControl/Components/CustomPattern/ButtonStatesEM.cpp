#include "ButtonStatesEM.h"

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
	namespace Components
	{

		bool ButtonStatesEM::IsPressed(ButtonStates self)
		{
			ButtonStates temp = (self & ButtonStates::Depressed);
			return (temp == ButtonStates::Depressed);
		}

		bool ButtonStatesEM::IsLit(ButtonStates self)
		{
			return ((self & ButtonStates::Illuminated) == ButtonStates::Illuminated);
		}

		ButtonStates ButtonStatesEM::Lit(ButtonStates self)
		{
			if (IsLit(self))
			{
				return self;
			}
			else
			{
				return (self | ButtonStates::Illuminated);
			}
		}

		ButtonStates ButtonStatesEM::Pressed(ButtonStates self)
		{
			if (IsPressed(self))
			{
				return self;
			}
			else
			{
				return (self | ButtonStates::Depressed);
			}
		}

		ButtonStates ButtonStatesEM::Raised(ButtonStates self)
		{
			if (IsPressed(self))
			{
				return (self & ~ButtonStates::Depressed);
			}
			else
			{
				return self;
			}
		}

		ButtonStates ButtonStatesEM::Darkened(ButtonStates self)
		{
			if (IsLit(self))
			{
				return (self & ~ButtonStates::Illuminated);
			}
			else
			{
				return self;
			}

		}

		ButtonStates ButtonStatesEM::InverseDepression(ButtonStates self)
		{
			if (IsPressed(self))
			{
				return Raised(self);
			}
			else
			{
				return Pressed(self);
			}
		}
	}
}
