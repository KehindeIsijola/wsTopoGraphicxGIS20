#pragma once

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 11/13/2008 1:12:13 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;

namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// HighlightEventArgs
		/// </summary>
		public ref class HighlightEventArgs : EventArgs
		{
			#pragma region Private Variables

		private:
			bool _isHighlighted = false;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of HighlightEventArgs
			/// </summary>
		public:
			HighlightEventArgs(bool isHighlighted);

			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// Gets or sets whether or not the control is now highlighted
			/// </summary>
			property bool IsHighlighted
			{
				bool get();
			protected:
				void set(bool value);
			}

			#pragma endregion



		};
	}
}
