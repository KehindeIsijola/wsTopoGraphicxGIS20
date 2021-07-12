#pragma once
#include "/TopoGraphicxGIS20/PrintLayoutControl/Projections/Transforms/Transform.h"

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
//namespace TopoGraphicxGIS { namespace Projections { ref class ITransform; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/24/2009 12:01:21 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


using namespace System::Collections::Generic;


namespace TopoGraphicxGIS
{
	namespace Projections
	{


		/// <summary>
		/// TransformManager
		/// </summary>
		public ref class TransformManager
		{
			#pragma region Private Variables

		private:
			initonly List<ITransform^> ^_transforms;
			static initonly TransformManager ^_defaultManager = gcnew TransformManager();
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of TransformManager
			/// </summary>
		public:
			TransformManager();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Given the proj4 string, returns the matching transform eg: tmerc.
			/// </summary>
			/// <param name="name">The string name</param>
			/// <returns>The ITransform that has the matching proj4 name</returns>
			ITransform ^GetProj4(String ^name);

			/// <summary>
			/// Given the .prj name (ESRI wkt), returns the matching transform
			/// </summary>
			/// <param name="name">The string name for the trnasform eg. Transverse_Mercator</param>
			/// <returns>The ITransform that has the matching ESRI wkt name</returns>
			ITransform ^GetProjection(String ^name);



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// The entire list of transforms
			/// </summary>
			property List<ITransform^> ^Transforms
			{
				List<ITransform^> ^get();
			}

			/// <summary>
			/// Gets the default instance of the transform manager
			/// </summary>
			static property TransformManager ^DefaultTransformManager
			{
				TransformManager ^get();
			}


			#pragma endregion



		};
	}
}
