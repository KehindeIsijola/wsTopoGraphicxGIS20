#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Projections { ref class NadTables; } }
namespace TopoGraphicxGIS { namespace Projections { ref class NadTable; } }
namespace TopoGraphicxGIS { namespace Projections { ref class PhiLam; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/18/2009 9:31:11 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;


namespace TopoGraphicxGIS
{
	namespace Projections
	{


		/// <summary>
		/// GridShift
		/// </summary>
		public ref class GridShift sealed abstract
		{
		private:
			static constexpr double HUGE_VAL = double::MaxValue;
			static constexpr int MAX_TRY = 9;
			static constexpr int X = 0;
			static constexpr int Y = 1;
			static constexpr double TOL = 1E-12;

			#pragma region Private Variables

			static initonly NadTables ^_shift = gcnew NadTables();

			#pragma endregion


			#pragma region Methods

			/// <summary>
			/// Applies either a forward or backward gridshift based on the specified name
			/// </summary>
			/// <param name="names"></param>
			/// <param name="inverse"></param>
			/// <param name="points"></param>
			/// <param name="startIndex"></param>
			/// <param name="numPoints"></param>
		public:
			static void Apply(array<String^> ^names, bool inverse, array<array<double>^> ^points, int startIndex, Int64 numPoints);


		private:
			static PhiLam Convert(PhiLam input, bool inverse, NadTable ^table);


			/// <summary>
			/// 
			/// </summary>
			/// <param name="t"></param>
			/// <param name="ct"></param>
			/// <returns></returns>
			static PhiLam NadInterpolate(PhiLam t, NadTable ^ct);

			/// <summary>
			/// Checks the edges to make sure that we are not attempting to interpolate 
			/// from cells that don't exist.
			/// </summary>
			/// <param name="iPhi">The cell index in the phi direction</param>
			/// <param name="iLam">The cell index in the lambda direction</param>
			/// <param name="table">The table with the values</param>
			/// <returns>A PhiLam that has the shift coefficeints.</returns>
			static PhiLam GetValue(int iPhi, int iLam, NadTable ^table);



			#pragma endregion

			#pragma region Properties



			#pragma endregion



		};
	}
}
