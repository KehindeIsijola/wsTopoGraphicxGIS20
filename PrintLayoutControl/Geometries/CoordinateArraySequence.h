#pragma once

#include "ICoordinateSequence.h"
#include "Enums.h"
#include "Dimension.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Geometries { ref class ICoordinateSequence; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IEnvelope; } }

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
// The orginal for this code was obtained from Net Topology Suite
// The code has been modified for use in TopoGraphicxGIS

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::Text;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>
		/// The <c>ICoordinateSequence</c> implementation that <c>Geometry</c>s use by default.
		/// In this implementation, Coordinates returned by ToArray and Coordinate are live --
		/// modifications to them are actually changing the
		/// CoordinateSequence's underlying data.
		/// </summary>
		[Serializable]
		public ref class CoordinateArraySequence : ICoordinateSequence
		{

			#pragma region Private Variables

		private:
			array<Coordinate^> ^_coordinates;
			int _versionID = 0;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new array sequence dimensioned with exactly 1 coordinate that is empty.
			/// </summary>
		public:
			CoordinateArraySequence();

			/// <summary>
			/// Creates a new array sequence dimensioned with exactly 1 coordinate, which is set to the coordinate
			/// </summary>
			/// <param name="coordinate">The ICoordinate to use when constructing this sequence</param>
			CoordinateArraySequence(Coordinate ^coordinate);

			/// <summary>
			/// Creates a new CoordinateArraySequence whose members are 
			/// </summary>
			/// <param name="coordinates">The existing list whose members will be copied to the array.</param>
			CoordinateArraySequence(IEnumerable<Coordinate^> ^coordinates);

			/// <summary>
			/// Constructs a sequence based on the given array (the array is not copied).
			/// </summary>
			/// <param name="coordinates">The coordinate array that will be referenced.</param>
			CoordinateArraySequence(array<Coordinate^> ^coordinates);

			/// <summary>
			/// Constructs a sequence of a given size, populated with new Coordinates.
			/// </summary>
			/// <param name="size">The size of the sequence to create.</param>
			CoordinateArraySequence(int size);

			/// <summary>
			/// Constructs a sequence based on the given array (the array is not copied).
			/// </summary>
			/// <param name="coordSeq">The coordinate array that will be referenced.</param>      
			CoordinateArraySequence(ICoordinateSequence ^coordSeq);

			// This is called by all of the constructors to try to reduce redundancy
		private:
			void Configure(array<Coordinate^> ^inCoords);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Adds a single item to the array.  This is very slow for arrays because it has to 
			/// copy all the values into a new array.
			/// </summary>
			/// <param name="item"></param>
		public:
			virtual void Add(Coordinate ^item);

			/// <summary>
			/// Clears the array, reducing the measure to 1 empty coordinate.
			/// </summary>
			virtual void Clear();

			/// <summary>
			/// Tests to see if the array contains the specified item
			/// </summary>
			/// <param name="item">the ICoordinate to test</param>
			/// <returns>True if the value is in the array.</returns>
			virtual bool Contains(Coordinate ^item);


			/// <summary>
			/// Creates a deep copy of the object.
			/// </summary>
			/// <returns>The deep copy.</returns>
			virtual Object ^Clone();

			/// <summary>
			/// Copies all of the members from this sequence into the specifeid array.
			/// </summary>
			/// <param name="array">The array of Icoordinates to copy values to.</param>
			/// <param name="arrayIndex">The starting index</param>
			virtual void CopyTo(array<Coordinate^> ^array_Renamed, int arrayIndex);


			/// <summary>
			/// Expands the given Envelope to include the coordinates in the sequence.
			/// Does not modify the original envelope, but rather returns a copy of the
			/// original envelope after being modified.
			/// </summary>
			/// <param name="env">The envelope use as the starting point for expansion.  This envelope will not be modified.</param>
			/// <returns>The newly created envelope that is the expanded version of the original.</returns>
			virtual IEnvelope ^ExpandEnvelope(IEnvelope ^env);

			/// <summary>
			/// Returns an enumerator object for cycling through each of the various members of the array.
			/// BEWARE!  This will bypass the VersionID code.  Since ICoordinateSequence does not contain
			/// the GetEnumerator methods, using an ICoordinateSequence should safely advance the version
			/// during changes.
			/// </summary>
			/// <returns>An Enumerator for this array.</returns>
			virtual IEnumerator<Coordinate^> ^GetEnumerator();
			virtual IEnumerator ^IEnumerable_GetEnumerator() sealed = IEnumerable::GetEnumerator;


			/// <summary>
			/// Returns the ordinate of a coordinate in this sequence.
			/// Ordinate indices 0 and 1 are assumed to be X and Y.
			/// Ordinates indices greater than 1 have user-defined semantics
			/// (for instance, they may contain other dimensions or measure values).
			/// </summary>
			/// <param name="index">The coordinate index in the sequence.</param>
			/// <param name="ordinate">The ordinate index in the coordinate (in range [0, dimension-1]).</param>
			/// <returns></returns>
			virtual double GetOrdinate(int index, Ordinates ordinate);

			/// <summary>
			/// For arrays, this is very inneficient.  This will copy all the members
			/// except for the item to a new array.
			/// </summary>
			/// <param name="item">The item to remove.</param>
			/// <returns>Boolean, true if a match was found and an item was removed, false otherwise.</returns>
			virtual bool Remove(Coordinate ^item);

			/// <summary>
			/// Sets the value for a given ordinate of a coordinate in this sequence.
			/// </summary>
			/// <param name="index">The coordinate index in the sequence.</param>
			/// <param name="ordinate">The ordinate index in the coordinate (in range [0, dimension-1]).</param>
			/// <param name="value">The new ordinate value.</param>
			virtual void SetOrdinate(int index, Ordinates ordinate, double value);

			/// <summary>
			///This method exposes the internal Array of Coordinate Objects.       
			/// </summary>
			/// <returns></returns>
			virtual array<Coordinate^> ^ToCoordinateArray();

			/// <summary>
			/// Returns the string representation of the coordinate array.
			/// </summary>
			/// <returns></returns>
			virtual String ^ToString() override;

			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// Returns the length of the coordinate sequence.
			/// </summary>
			property int Count
			{
				virtual int get();
			}


			/// <summary>
			/// Returns the dimension (number of ordinates in each coordinate) for this sequence.
			/// </summary>
			/// <value></value>
			property int Dimension
			{
				virtual int get();
			}

			/// <summary>
			/// CoordinateArraySequences are not ReadOnly
			/// </summary>
			property bool IsReadOnly
			{
				virtual bool get();
			}



			/// <summary>
			/// Direct accessor to an ICoordinate
			/// </summary>
			/// <param name="Index">An integer index in this array sequence</param>
			/// <returns>An ICoordinate for the specified index</returns>
			property Coordinate ^default[int]
			{
				virtual Coordinate ^get(int Index);
				virtual void set(int Index, Coordinate ^value);
			}

			/// <summary>
			/// Every time a member is added to, subtracted from, or edited in the sequence,
			/// this VersionID is incremented.  This doesn't uniquely separate this sequence
			/// from other sequences, but rather acts as a way to rapidly track if changes
			/// have occured against a cached version.
			/// </summary>
			property int VersionID
			{
				virtual int get() sealed;
			}



			#pragma endregion



			/// <summary>
			/// Increments the version with the understanding that we are using integers.  If the user
			/// uses too many version, it will cycle around.  The statistical odds of accidentally
			/// reaching the same value as a previous version should be small enough to prevent
			/// conflicts.
			/// </summary>
		private:
			void IncrementVersion();
		};
	}
}
