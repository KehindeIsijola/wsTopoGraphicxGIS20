#pragma once

#include "HJustifications.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 1/20/2009 1:52:19 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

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


		/// <summary>
		/// The object given back when a panel is added to the status bar.  This object can
		/// be used to 
		/// </summary>
		public interface class IStatusBarItem
		{
			/// <summary>
			/// Gets/Sets the Alignment of the text
			/// </summary>
			property HJustifications Alignment{HJustifications get(); void set(HJustifications value);}

			/// <summary>
			/// Gets/Sets whether or not this StatusBarItem should auto size itself
			/// </summary>
			property bool AutoSize{bool get(); void set(bool value);}

			/// <summary>
			/// Gets/Sets the minimum allowed width for this StatusBarItem
			/// </summary>
			property int MinWidth{int get(); void set(int value);}

			/// <summary>
			/// Gets/Sets the Text within the StatusBarItem
			/// </summary>
			property String ^Text{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets/Sets the width of the StatusBarItem
			/// </summary>
			property int Width{int get(); void set(int value);}
		};
	}
}
