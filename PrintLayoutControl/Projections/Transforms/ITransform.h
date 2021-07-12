#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Projections { ref class ProjectionInfo; } }
namespace TopoGraphicxGIS { namespace Projections { ref class Factors; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/23/2009 3:58:48 PM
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
		/// ITransform
		/// </summary>
		public interface class ITransform /*: ICloneable*/
		{
			/// <summary>
			/// Creates a new instance of GeoGroup
			/// </summary>
		public:

			#pragma region Methods

			/// <summary>
			/// Initializes the parameters from the projection info
			/// </summary>
			/// <param name="proj">The projection information used to control this transform</param>
			void Init(ProjectionInfo ^proj);
		//	ITransform^ Copy();

			/// <summary>
			/// Transforms all the coordinates by cycling through them in a loop, 
			/// transforming each one.  Only the 0 and 1 values of each coordinate will be 
			/// transformed, higher dimensional values will be copied.
			/// </summary>
			void Forward(array<array<double>^> ^points, int startIndex, int numPoints);


			/// <summary>
			/// Transforms all the coordinates by cycling through them in a loop, 
			/// transforming each one.  Only the 0 and 1 values of each coordinate will be 
			/// transformed, higher dimensional values will be copied.
			/// </summary>
			void Inverse(array<array<double>^> ^points, int startIndex, int numPoints);

			/// <summary>
			/// Special factor calculations for a factors calculation
			/// </summary>
			/// <param name="lp"></param>
			/// <param name="p"></param>
			/// <param name="fac"></param>
			void Special(array<double> ^lp, ProjectionInfo ^p, Factors ^fac);
			#pragma endregion

			#pragma region Properties

		public:

			/// <summary>
			/// Gets or sets the string name of this projection.  This should uniquely define the projection,
			/// and controls what appears in the .prj files.  This name is required.
			/// </summary>
			property String ^Name{String ^get();}

			/// <summary>
			/// Gets or sets the string name of this projection as it is known to proj4, or should appear 
			/// in a proj4 string.  This name is required to read and write to proj4 strings.
			/// </summary>
			property String ^Proj4Name{String ^get();}

			/// <summary>
			/// This is the list of alternate names to check besides the Proj4Name.  This will not be used 
			/// for writing Proj4 strings, but may be helpful for reading them.
			/// </summary>
			property array<String^> ^Proj4Aliases{array<String^> ^get();}

			#pragma endregion



		};
	}
}
