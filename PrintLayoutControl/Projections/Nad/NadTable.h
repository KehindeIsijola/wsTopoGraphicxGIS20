#pragma once

#include "PhiLam.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/17/2009 1:47:05 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::IO;


namespace TopoGraphicxGIS
{
	namespace Projections
	{


		/// <summary>
		/// NadRecord is a single entry from an lla file
		/// </summary>
		[Serializable]
		public ref class NadTable
		{
			/// <summary>
			/// The character based id for this record
			/// </summary>
		private:
			String ^_name;

			/// <summary>
			/// The lower left coordinate
			/// </summary>
			PhiLam _lowerLeft;

			/// <summary>
			/// The delta lambda and delta phi for a single cell
			/// </summary>
			PhiLam _cellSize;

			/// <summary>
			/// The total count of coordinates in the lambda direction
			/// </summary>
			int _numLambdas = 0;

			/// <summary>
			/// The total count of coordinates in the phi direction
			/// </summary>
			int _numPhis = 0;

			/// <summary>
			/// The set of conversion matrix coefficients for lambda
			/// </summary>
			array<array<PhiLam>^> ^_cvs;

			/// <summary>
			/// Converts degree values into radians 
			/// </summary>
			static constexpr double DegToRad = Math::PI / 180;

			// I think this converts micro-seconds of arc to radians
			static constexpr double USecToRad = 4.848136811095359935899141023e-12;

			/// <summary>
			/// Creates a blank nad table
			/// </summary>
		public:
			NadTable();

			/// <summary>
			/// Creates a new instance of a NadTable from the specified stream
			/// </summary>
			/// <param name="llaFileStream"></param>
			NadTable(Stream ^llaFileStream);


			#pragma region Methods


			/// <summary>
			/// Reads a given text file with the *.lla extension
			/// </summary>
			/// <param name="filename">The string filename to parse</param>
			void ReadLlaFile(String ^filename);



			/// <summary>
			/// So that we can read from an embedded stream, this reads a NadTable
			/// from any stream, not just a filename.
			/// </summary>
			/// <param name="str">The stream to read</param>
			void ReadStream(Stream ^str);





			/// <summary>
			/// Gets or sets the string name for this record
			/// </summary>
			property String ^Name
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the lower left corner in radians
			/// </summary>
			property PhiLam LowerLeft
			{
				PhiLam get();
				void set(PhiLam value);
			}

			/// <summary>
			/// Gets or sets the angular cell size in radians
			/// </summary>
			property PhiLam CellSize
			{
				PhiLam get();
				void set(PhiLam value);
			}

			/// <summary>
			/// Gets or sets the integer count of phi coefficients
			/// </summary>
			property int NumPhis
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the integer count of lambda coefficients
			/// </summary>
			property int NumLambdas
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the array of lambda coefficients organized 
			/// in a spatial table (phi major)
			/// </summary>
			property array<array<PhiLam>^> ^CVS
			{
				array<array<PhiLam>^> ^get();
				void set(array<array<PhiLam>^> ^value);
			}



			#pragma endregion

		};
	}
}
