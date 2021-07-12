#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Projections { ref class ProjectionInfo; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/24/2009 9:10:23 AM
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
		/// Reproject
		/// </summary>
		public ref class Reproject sealed abstract
		{
			#pragma region Private Variables

		private:
			static constexpr double Eps = 1E-12;
			static constexpr int X = 0;
			static constexpr int Y = 1;
			static constexpr int Lam = 0;
			static constexpr int Phi = 1;

			#pragma endregion

			#pragma region Constructors



			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// 
			/// </summary>
			/// <param name="points"></param>
			/// <param name="source"></param>
			/// <param name="dest"></param>
			/// <param name="startIndex"></param>
			/// <param name="numPoints"></param>
		public:
			static void ReprojectPoints(array<array<double>^> ^points, ProjectionInfo ^source, ProjectionInfo ^dest, int startIndex, int numPoints);

		private:
			static void ConvertToProjected(ProjectionInfo ^dest, array<array<double>^> ^points, int startIndex, int numPoints);

			static void DatumTransform(ProjectionInfo ^source, ProjectionInfo ^dest, array<array<double>^> ^points, int startIndex, int numPoints);

			static void ConvertToLatLon(ProjectionInfo ^source, array<array<double>^> ^points, int startIndex, int numPoints);

			static double Adjlon(double lon);



			#pragma endregion

			#pragma region Properties



			#pragma endregion





		};
	}
}
