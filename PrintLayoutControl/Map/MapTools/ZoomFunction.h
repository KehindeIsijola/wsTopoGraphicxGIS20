#pragma once

#include "MapFunction.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Map { ref class IMapFrame; } }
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

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// PanTool
		/// </summary>
		public ref class ZoomFunction : MapFunction
		{
			#pragma region Private Variables

		private:
			Timer ^_zoomTimer;
			IMapFrame ^_mapFrame;
			Rectangle ^_client;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of PanTool
			/// </summary>
		public:
			ZoomFunction(IMap ^inMap);

		private:
			void Configure();

			void ZoomTimerTick(Object ^sender, EventArgs ^e);

			#pragma endregion



			#pragma region Protected Methods


			/// <summary>
			/// Mouse Wheel
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnMouseWheel(GeoMouseArgs ^e) override;


			#pragma endregion

		};
	}
}
