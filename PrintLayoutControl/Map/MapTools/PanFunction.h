#pragma once

using namespace System;

#include "MapFunction.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Map { ref class IMap; } }
namespace TopoGraphicxGIS { namespace Map { ref class GeoMouseArgs; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/11/2008 3:54:51 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


using namespace System::Drawing;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// PanTool
		/// </summary>
		public ref class PanFunction : MapFunction
		{
			#pragma region Private Variables

		private:
			bool _isDragging = false;
			bool _preventDrag = false;
			Point ^_dragStart;
			Rectangle ^_source;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of PanTool
			/// </summary>
		public:
			PanFunction(IMap ^inMap);




			#pragma endregion

			#pragma region Methods



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// This indicates that this tool is currently being used.
			/// </summary>
			property bool IsDragging
			{
				bool get();
			}

			#pragma endregion

			#pragma region Protected Methods


			/// <summary>
			/// Handles the actions that the tool controls during the OnMouseDown event
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnMouseDown(GeoMouseArgs ^e) override;

			/// <summary>
			/// Handles the mouse move event, changing the viewing extents to match the movements
			/// of the mouse if the lef tmouse button is down.
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseMove(GeoMouseArgs ^e) override;

			/// <summary>
			/// Mouse Up
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseUp(GeoMouseArgs ^e) override;






			#pragma endregion

		};
	}
}
