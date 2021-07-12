#pragma once

#include "MapFunction.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Map { ref class IMap; } }
namespace TopoGraphicxGIS { namespace Map { ref class MapDrawArgs; } }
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/29/2008 3:21:30 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Diagnostics;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// SelectTool
		/// </summary>
		public ref class SelectFunction : MapFunction
		{
			#pragma region Private Variables

		private:
			bool _isDragging = false;
			System::Drawing::Point ^_startPoint;
			Coordinate ^_geoStartPoint;
			System::Drawing::Point ^_currentPoint;

			initonly Pen ^_selectionPen;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of SelectTool
			/// </summary>
		public:
			SelectFunction(IMap ^inMap);

			#pragma endregion

			/// <summary>
			/// 
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnDraw(MapDrawArgs ^e) override;

			/// <summary>
			/// Handles the MouseDown 
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseDown(GeoMouseArgs ^e) override;

			/// <summary>
			/// Handles MouseMove
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseMove(GeoMouseArgs ^e) override;

			/// <summary>
			/// Handles the Mouse Up situation
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseUp(GeoMouseArgs ^e) override;

		private:
			void HandleSelection(IEnvelope ^tolerant, IEnvelope ^strict);


		};
	}
}
