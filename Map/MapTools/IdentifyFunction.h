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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/2/2009 12:18:49 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Forms;
namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// IdentifyFunction
		/// </summary>
		public ref class IdentifyFunction : MapFunction
		{
			#pragma region Private Variables

		private:
			FeatureIdentifier ^frmFeatureIdentifier;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of IdentifyFunction
			/// </summary>
		public:
			IdentifyFunction(IMap ^inMap);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Overrides the OnMouseUp event to handle the situation where we are tyring to
			/// identify the vector features in the specified area.
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnMouseUp(GeoMouseArgs ^e) override;

		private:
			void Identify(IEnumerable<ILayer^> ^layers, IEnvelope ^strict, IEnvelope ^tolerant);

			#pragma endregion

			#pragma region Properties



			#pragma endregion



		};
	}
}
