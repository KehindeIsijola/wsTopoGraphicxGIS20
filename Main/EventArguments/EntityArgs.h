#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Interfaces Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll for the TopoGraphicxGIS 6.0 project
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in August, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;
using namespace System::Windows::Forms;

namespace TopoGraphicxGIS
{
	namespace Main
	{
		/// <summary>
		/// An EventArgs for controling actions that need to pass an object
		/// </summary>
		public ref class EntityArgs : System::EventArgs
		{
			#pragma region Private Variables

		private:
			Object ^_entity;
			MouseEventArgs ^_mouseArgs;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// A constructor for EntityArgs
			/// </summary>
			/// <param name="inEntity">Any object</param>
			/// <param name="inMouseArgs">The usual MouseEventArgs</param>
		public:
			EntityArgs(Object ^inEntity, MouseEventArgs ^inMouseArgs);

			#pragma endregion

			#pragma region Public Methods
			/// <summary>
			/// An object to track
			/// </summary>
			property Object ^Entity
			{
				Object ^get();
			protected:
				void set(Object ^value);
			}

			/// <summary>
			/// The mouse arguments
			/// </summary>
			property MouseEventArgs ^MouseArgs
			{
				MouseEventArgs ^get();
			protected:
				void set(MouseEventArgs ^value);
			}

			#pragma endregion
		};

	}
}
