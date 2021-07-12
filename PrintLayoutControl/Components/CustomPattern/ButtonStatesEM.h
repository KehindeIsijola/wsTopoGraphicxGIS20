#pragma once

#include "ButtonStates.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/2/2009 9:51:15 AM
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
	namespace Components
	{


		/// <summary>
		/// ButtonStatesEM
		/// </summary>
		public ref class ButtonStatesEM sealed abstract
		{
			/// <summary>
			/// Returns true if the button state is depressed
			/// </summary>
			/// <param name="self">the button state</param>
			/// <returns>Boolean, true if the button is currently pressed</returns>
		public:
			static bool IsPressed(ButtonStates self);

			/// <summary>
			/// Returns true if the button state is illuminated
			/// </summary>
			/// <param name="self">The button state</param>
			/// <returns>Boolean, true if the button is currently illuminated</returns>
			static bool IsLit(ButtonStates self);

			/// <summary>
			/// Sets the state to being lit
			/// </summary>
			/// <param name="self">This button state</param>
			static ButtonStates Lit(ButtonStates self);

			/// <summary>
			/// Sets the state to being Depressed
			/// </summary>
			/// <param name="self">This button state</param>
			static ButtonStates Pressed(ButtonStates self);

			/// <summary>
			/// Removes the pressed condition from the button
			/// </summary>
			/// <param name="self">This button state</param>
			static ButtonStates Raised(ButtonStates self);

			/// <summary>
			/// Removes the lit condition from the button
			/// </summary>
			/// <param name="self">This button state</param>
			static ButtonStates Darkened(ButtonStates self);

			/// <summary>
			/// Changes pressed to unpressed or unpressed to pressed
			/// </summary>
			/// <param name="self"></param>
			static ButtonStates InverseDepression(ButtonStates self);



		};
	}
}
