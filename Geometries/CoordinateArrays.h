#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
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
// The Original Code is from the Net Topology Suite
//
// The Initial Developer to integrate this code into TopoGraphicxGIS 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;

namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>
		///	Useful utility functions for handling Coordinate arrays.
		/// </summary>
		public ref class CoordinateArrays sealed abstract
		{
			/// <summary>
			/// Finds a <see cref="Coordinate "/> in a list of <see cref="Coordinate "/>s 
			/// which is not contained in another list of <see cref="Coordinate "/>s.
			/// </summary>
			/// <param name="testPts">The <see cref="Coordinate" />s to test.</param>
			/// <param name="pts">An array of <see cref="Coordinate" />s to test the input points against.</param>
			/// <returns>
			/// A <see cref="Coordinate" /> from <paramref name="testPts" /> 
			/// which is not in <paramref name="pts" />, or <c>null</c>.
			/// </returns>
		public:
			static Coordinate ^PointNotInList(array<Coordinate^> ^testPts, array<Coordinate^> ^pts);

			/// <summary>
			/// Compares two <see cref="Coordinate" /> arrays
			/// in the forward direction of their coordinates,
			/// using lexicographic ordering.
			/// </summary>
			/// <param name="pts1"></param>
			/// <param name="pts2"></param>
			/// <returns></returns>
			static int Compare(array<Coordinate^> ^pts1, array<Coordinate^> ^pts2);

			/// <summary>
			/// Determines which orientation of the <see cref="Coordinate" /> array is (overall) increasing.
			/// In other words, determines which end of the array is "smaller"
			/// (using the standard ordering on <see cref="Coordinate" />).
			/// Returns an integer indicating the increasing direction.
			/// If the sequence is a palindrome, it is defined to be
			/// oriented in a positive direction.
			/// </summary>
			/// <param name="pts">The array of Coordinates to test.</param>
			/// <returns>
			/// <c>1</c> if the array is smaller at the start or is a palindrome,
			/// <c>-1</c> if smaller at the end.
			/// </returns>
			static int IncreasingDirection(IList<Coordinate^> ^pts);

			/// <summary>
			/// Determines whether two <see cref="Coordinate" /> arrays of equal length
			/// are equal in opposite directions.
			/// </summary>
			/// <param name="pts1"></param>
			/// <param name="pts2"></param>
			/// <returns></returns>
		private:
			static bool IsEqualReversed(array<Coordinate^> ^pts1, array<Coordinate^> ^pts2);

			/// <summary>
			/// Creates a deep copy of the argument <c>Coordinate</c> array.
			/// </summary>
			/// <param name="coordinates">Array of Coordinates.</param>
			/// <returns>Deep copy of the input.</returns>
		public:
			static array<Coordinate^> ^CopyDeep(array<Coordinate^> ^coordinates);

			/// <summary>
			/// Converts the given <see cref="IList" /> of 
			/// <see cref="Coordinate" />s into a <see cref="Coordinate" /> array.
			/// </summary>
			/// <param name="coordList"><see cref="IList" /> of coordinates.</param>
			/// <returns></returns>
			/// <exception cref="InvalidCastException">
			/// If <paramref name="coordList"/> contains not only <see cref="Coordinate" />s.
			/// </exception>
			[Obsolete("Use generic method instead")]
			static array<Coordinate^> ^ToCoordinateArray(IList ^coordList);

			/// <summary>
			/// Converts the given <see cref="IList" /> of 
			/// <see cref="Coordinate" />s into a <see cref="Coordinate" /> array.
			/// </summary>
			/// <param name="coordList"><see cref="IList" /> of coordinates.</param>
			/// <returns></returns>
			static array<Coordinate^> ^ToCoordinateArray(IList<Coordinate^> ^coordList);

			/// <summary>
			/// Returns whether Equals returns true for any two consecutive
			/// coordinates in the given array.
			/// </summary>
			/// <param name="coords">Array of Coordinates.</param>
			/// <returns>true if coord has repeated points; false otherwise.</returns>
			  static bool HasRepeatedPoints(IEnumerable<Coordinate^> ^coords);

			/// <summary>
			/// Returns either the given coordinate array if its length is greater than
			/// the given amount, or an empty coordinate array.
			/// </summary>
			/// <param name="n">Length amount.</param>
			/// <param name="c">Array of Coordinates.</param>
			/// <returns>New Coordinate array.</returns>
			  static array<Coordinate^> ^AtLeastNCoordinatesOrNothing(int n, array<Coordinate^> ^c);

			/// <summary>
			/// If the coordinate array argument has repeated points,
			/// constructs a new array containing no repeated points.
			/// Otherwise, returns the argument.
			/// </summary>
			/// <param name="coords"></param>
			/// <returns></returns>        
			  static IList<Coordinate^> ^RemoveRepeatedPoints(IList<Coordinate^> ^coords);

			/// <summary>
			/// Reverses the coordinates in an array in-place.
			/// </summary>
			/// <param name="coord">Array of Coordinates.</param>
			  static void Reverse(array<Coordinate^> ^coord);

			/// <summary>
			/// Returns <c>true</c> if the two arrays are identical, both <c>null</c>, or pointwise
			/// equal (as compared using Coordinate.Equals).
			/// </summary>
			/// <param name="coord1">First array of Coordinates.</param>
			/// <param name="coord2">Second array of Coordinates.</param>
			/// <returns><c>true</c> if two Coordinates array are equals; false otherwise</returns>
			  static bool Equals(array<Coordinate^> ^coord1, array<Coordinate^> ^coord2);

			/// <summary>
			/// Compares two <see cref="Coordinate" /> arrays
			/// in the forward direction of their coordinates,
			/// using lexicographic ordering.
			/// </summary>        
		public:
			ref class ForwardComparator : IComparer<array<Coordinate^>^>
			{
				/// <summary>
				/// Compares the specified <see cref="Coordinate" />s arrays.
				/// </summary>
				/// <param name="pts1"></param>
				/// <param name="pts2"></param>
				/// <returns></returns>
			public:
				virtual int Compare(array<Coordinate^> ^pts1, array<Coordinate^> ^pts2);
			};

			/// <summary>
			/// A comparator for <see cref="Coordinate" /> arrays modulo their directionality.
			/// E.g. if two coordinate arrays are identical but reversed
			/// they will compare as equal under this ordering.
			/// If the arrays are not equal, the ordering returned
			/// is the ordering in the forward direction.
			/// </summary>        
		public:
			ref class BidirectionalComparator : IComparer<array<Coordinate^>^>
			{
				/// <summary>
				/// 
				/// </summary>
				/// <param name="pts1"></param>
				/// <param name="pts2"></param>
				/// <returns></returns>
			public:
				virtual int Compare(array<Coordinate^> ^pts1, array<Coordinate^> ^pts2);

				/// <summary>
				/// 
				/// </summary>
				/// <param name="pts1"></param>
				/// <param name="pts2"></param>
				/// <returns></returns>
				virtual int OLDcompare(array<Coordinate^> ^pts1, array<Coordinate^> ^pts2);
			};

			/// <summary>
			/// Returns <c>true</c> if the two arrays are identical, both <c>null</c>, or pointwise
			/// equal, using a user-defined <see cref="IComparer" /> 
			/// for <see cref="Coordinate" />s.
			/// </summary>
			/// <param name="coord1">An array of <see cref="Coordinate" />s.</param>
			/// <param name="coord2">Another array of <see cref="Coordinate" />s.</param>
			/// <param name="coordinateComparer">
			///  A <see cref="IComparer" /> for <see cref="Coordinate" />s.
			/// </param>
			/// <returns></returns>
		public:
			static bool Equals(array<Coordinate^> ^coord1, array<Coordinate^> ^coord2, IComparer<array<Coordinate^>^> ^coordinateComparer);

			/// <summary>
			/// Returns the minimum coordinate, using the usual lexicographic comparison.
			/// </summary>
			/// <param name="coordinates">Array to search.</param>
			/// <returns>The minimum coordinate in the array, found using <c>CompareTo</c>.</returns>
			/// <seeaalso cref="Coordinate.CompareTo"/>
			  static Coordinate ^MinCoordinate(array<Coordinate^> ^coordinates);

			/// <summary>
			/// Shifts the positions of the coordinates until <c>firstCoordinate</c> is first.
			/// </summary>
			/// <param name="coordinates">Array to rearrange.</param>
			/// <param name="firstCoordinate">Coordinate to make first.</param>
			  static void Scroll(array<Coordinate^> ^coordinates, Coordinate ^firstCoordinate);

			/// <summary>
			/// Returns the index of <paramref name="coordinate" /> in <paramref name="coordinates" />.
			/// The first position is 0; the second is 1; etc.
			/// </summary>
			/// <param name="coordinate">A <see cref="Coordinate" /> to search for.</param>
			/// <param name="coordinates">A <see cref="Coordinate" /> array to search.</param>
			/// <returns>The position of <c>coordinate</c>, or -1 if it is not found.</returns>
			  static int IndexOf(Coordinate ^coordinate, array<Coordinate^> ^coordinates);

			/// <summary>
			/// Extracts a subsequence of the input <see cref="Coordinate" /> array
			/// from indices <paramref name="start" /> to <paramref name="end"/> (inclusive).
			/// </summary>
			/// <param name="pts">The input array.</param>
			/// <param name="start">The index of the start of the subsequence to extract.</param>
			/// <param name="end">The index of the end of the subsequence to extract.</param>
			/// <returns>A subsequence of the input array.</returns>
			static array<Coordinate^> ^Extract(array<Coordinate^> ^pts, int start, int end);

		};
	}
}
