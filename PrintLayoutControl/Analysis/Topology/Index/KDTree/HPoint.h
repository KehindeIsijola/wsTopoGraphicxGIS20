#pragma once

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/  Alternately, you can access an earlier version of this content from
// the the original author of the file, which is an adaptation of the Java KDTree library implemented by Levy 
// and Heckel. This simplified version is written by Marco A. Alvarez
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from the KDTreeDll
//
// The Initial Developer to integrate this code into MapWindow 6.0 is Ted Dunsford, shortly after 
// Allen Anselmo first added it to MapWinGeoProc in August 2008.  
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace KDTree
			{
				/// <summary>
				/// Hyper-Point class supporting KDTree class
				/// </summary>
				public ref class HPoint : Coordinate
				{

				private:
					initonly int _numDimensions;

					#pragma region Constructors

					/// <summary>
					/// Constructs a new HyperPoint where numDimensions indicates the size of the array for the coordinates
					/// </summary>
					/// <param name="numDimensions">The number of dimensions</param>
				public:
					HPoint(int numDimensions);

					/// <summary>
					/// Constructs a new HyperPoint where the specified array of doubles defines the internal coordinate values.
					/// </summary>
					/// <param name="inCoord">The in coordinate to use when constructing this hyper point.</param>
					HPoint(array<double> ^inCoord);

					#pragma endregion

					#pragma region Methods






					#pragma endregion



					#pragma region ICoordinate Members






					/// <summary>
					/// Calculates the distance in comparison with any coordinate.  The coordinate with fewer dimensions
					/// will determine the dimensionality for the comparison.
					/// </summary>
					/// <param name="p"></param>
					/// <returns></returns>
					double HyperDistance(HPoint ^p);

					/// <summary>
					/// Calculates the square of the Euclidean distance between this point and the other point.
					/// </summary>
					/// <param name="p">Any valid implementation of ICoordinate</param>
					/// <returns>A double representing the distances.</returns>
					double SquareHyperDistance(HPoint ^p);



					/// <summary>
					/// Gets or sets the actual values for this class.
					/// </summary>
					property array<double> ^Values
					{
						array<double> ^get();
						void set(array<double> ^value);
					}

					#pragma endregion


					#pragma region Static Methods

					/// <summary>
					/// A Static method for returning the square distance between two coordinates
					/// </summary>
					/// <param name="x">One coordinate</param>
					/// <param name="y">A second coordinate</param>
					/// <returns>A double representing the square distance</returns>
					static double SquareDistance(HPoint ^x, HPoint ^y);

					/// <summary>
					/// Calculates the Euclidean distance between the two coordinates
					/// </summary>
					/// <param name="x">An ICoordinate</param>
					/// <param name="y">Another ICoordinate</param>
					/// <returns>A double representing the distance</returns>
					static double EuclideanDistance(HPoint ^x, HPoint ^y);


					#pragma endregion

				};
			}
		}
	}
}
