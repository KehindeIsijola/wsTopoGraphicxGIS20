#pragma once

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/  Alternately, you can access an earlier version of this content from
// the Net Topology Suite, which is protected by the GNU Lesser Public License
// http://www.gnu.org/licenses/lgpl.html and the sourcecode for the Net Topology Suite
// can be obtained here: http://sourceforge.net/projects/nts.
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from a code project example:
// http://www.codeproject.com/KB/recipes/fortunevoronoi.aspx
// which is protected under the Code Project Open License
// http://www.codeproject.com/info/cpol10.aspx
//
// The Initial Developer to integrate this code into MapWindow 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
// Name              |   Date             |   Comments
// ------------------|--------------------|---------------------------------------------------------
// Benjamin Dittes   | August 10, 2005    |  Authored an original "Vector" class which enumerated an array of doubles
// Ted Dunsford      | August 26, 2009    |  Reformatted some code and use public structures for X and Y instead
//********************************************************************************************************

using namespace System;
using namespace MapWindow::Geometries;


namespace MapWindow
{
	namespace Analysis
	{
		/// <summary>
		/// A vector class, implementing all interesting features of vectors
		/// </summary>
		public value class Vector2
		{
			/// <summary>
			/// This double controls the test for equality so that values that
			/// are smaller than this value will be considered equal.
			/// </summary>
		public:
			static double Tolerance = 0;

			/// <summary>
			/// The x coordinate
			/// </summary>
			double X = 0;

			/// <summary>
			/// The y coordinate
			/// </summary>
			double Y = 0;


			/// <summary>
			/// Build a new vector
			/// </summary>
			/// <param name="x">The elements of the vector</param>
			Vector2(... array<double> ^x);


			/// <summary>
			/// Gets the dot product of this vector with itself
			/// </summary>
			property double SquaredLength
			{
				double get();
			}



			/// <summary>
			/// Transforms the vector into a coordinate with an x and y value
			/// </summary>
			/// <returns></returns>
			Coordinate ^ToCoordinate();

			/// <summary>
			/// True if any of the double values is not a number
			/// </summary>
			bool ContainsNan();



			/// <summary>
			/// Convert the vector into a reconstructable string representation
			/// </summary>
			/// <returns>A string from which the vector can be rebuilt</returns>
			virtual String ^ToString() override;

			/// <summary>
			/// Compares this vector with another one
			/// </summary>
			/// <param name="obj"></param>
			/// <returns></returns>
			virtual bool Equals(Object ^obj) override;

			/// <summary>
			/// Calculates the euclidean distance from this cell to another
			/// </summary>
			/// <returns>Vector2 stuff</returns>
			double Distance(Vector2 other);

		private:
			static bool TolerantEqual(double a, double b);

			/// <summary>
			/// Retrieves a hashcode that is dependent on the elements
			/// </summary>
			/// <returns>The hashcode</returns>
		public:
			virtual int GetHashCode() override;



			/// <summary>
			/// Get the scalar product of two vectors
			/// </summary>
			static double operator * (Vector2 a, Vector2 b);

			/// <summary>
			/// Overrides equality to use the tolerant equality
			/// </summary>
			/// <param name="a"></param>
			/// <param name="b"></param>
			/// <returns></returns>
			static bool operator == (Vector2 a, Vector2 b);

			/// <summary>
			/// Overrides equality to use the tolerant equality test
			/// </summary>
			/// <param name="a"></param>
			/// <param name="b"></param>
			/// <returns></returns>
			static bool operator != (Vector2 a, Vector2 b);

			/// <summary>
			/// Calculates the vector sum of these two vectors
			/// </summary>
			/// <param name="a">One vector to add</param>
			/// <param name="b">The second vector to add</param>
			/// <returns>The vector sum of the specified vectors</returns>
			static Vector2 operator + (Vector2 a, Vector2 b);

			/// <summary>
			/// Calculates the vector sum of these two vectors
			/// </summary>
			/// <param name="a">One vector to add</param>
			/// <param name="b">The second vector to add</param>
			/// <returns>The vector sum of the specified vectors</returns>
			static Vector2 operator - (Vector2 a, Vector2 b);



			/// <summary>
			/// Multiplies the vector by a scalar
			/// </summary>
			/// <param name="a">The vector to modify</param>
			/// <param name="scale">The double scale to multiply</param>
			/// <returns>A new Vector2</returns>
			static Vector2 operator * (Vector2 a, double scale);
			/// <summary>
			/// Multiplies the vector by a scalar
			/// </summary>
			/// <param name="a">The vector to modify</param>
			/// <param name="scale">The double scale to multiply</param>
			/// <returns>A new Vector2</returns>
			static Vector2 operator * (double scale, Vector2 a);




		};

	}
}
