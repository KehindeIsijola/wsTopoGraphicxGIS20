#pragma once

using namespace System;

#include "ICoordinateSequence.h"
#include "Enums.h"
#include "Dimension.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Geometries { ref class ICoordinateSequence; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IEnvelope; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll for the TopoGraphicxGIS 6.0 project
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in 2007.
// 
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
// Modified to support VersionID in July 2008 by Ted Dunsford
//********************************************************************************************************
using namespace System::Collections::Generic;

namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>
		/// An ICoordinateSequence based on a list instead of an array.
		/// </summary>
		public ref class CoordinateListSequence : ICoordinateSequence
		{
			#pragma region Variables

		private:
			List<Coordinate^> ^_internalList;
			int _versionID = 0;

			#pragma endregion


			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of a CoordinateListSequence
			/// </summary>
			/// <param name="coordinate"></param>
		public:
			CoordinateListSequence(Coordinate ^coordinate);

			/// <summary>
			/// Creates a new instance of a CoordinateListSequence
			/// </summary>
			CoordinateListSequence();



			/// <summary>
			/// Creates a new instance of a CoordinateListSequence
			/// </summary>
			/// <param name="coordinates">If this is a List of ICoordinates, the sequence will be a shallow list.  
			/// Otherwise, a List is created and shallow copies of each coordinate is added.</param>
			CoordinateListSequence(IEnumerable<Coordinate^> ^coordinates);

			/// <summary>
			/// Creates a new instance of CoordinateListSequence
			/// </summary>
			/// <param name="sequence">The sequence to use</param>
			CoordinateListSequence(ICoordinateSequence ^sequence);

			// Do configuration here
		private:
			void Configure(List<Coordinate^> ^inCoords);

			#pragma endregion



			#pragma region Methods


			/// <summary>
			/// Adds an item to the end of the CoordinateList
			/// </summary>
			/// <param name="item">An ICoordinate to add</param>
		public:
			virtual void Add(Coordinate ^item) sealed;

			/// <summary>
			/// Clears the list entirely.
			/// </summary>
			virtual void Clear() sealed;

			/// <summary>
			/// Creates a deep copy of this object
			/// </summary>
			/// <returns>CoordinateListSequence</returns>
			virtual Object ^Clone() sealed;

			/// <summary>
			/// Tests wheather or not the specified ICoordinate is contained in the list.
			/// </summary>
			/// <param name="item">An ICoordinate to test</param>
			/// <returns>Boolean, true if the list contains the item.</returns>
			virtual bool Contains(Coordinate ^item) sealed;

			/// <summary>
			/// Copies all the members of this list into the specified array.
			/// </summary>
			/// <param name="array">The array to copy values to.</param>
			/// <param name="arrayIndex">The 0 based integer index in the array at which copying begins</param>
			virtual void CopyTo(array<Coordinate^> ^array_Renamed, int arrayIndex) sealed;

			/// <summary>
			/// Expands the given Envelope to include the coordinates in the sequence.
			/// Does not modify the original envelope, but rather returns a copy of the
			/// original envelope after being modified.
			/// </summary>
			/// <param name="env">The envelope use as the starting point for expansion.  This envelope will not be modified.</param>
			/// <returns>The newly created envelope that is the expanded version of the original.</returns>
			virtual IEnvelope ^ExpandEnvelope(IEnvelope ^env) sealed;

			/// <summary>
			/// Obtains an enumerator for cycling through the list.  BEWARE!  This
			/// will return an underlying list enumerator, and so code that uses
			/// a foreach process or an enumerator will bypass the Version incrementing code.
			/// </summary>
			/// <returns>An Enumerator object for cycling through the list.</returns>
			virtual IEnumerator<Coordinate^> ^GetEnumerator() sealed;
			virtual System::Collections::IEnumerator ^System_Collections_IEnumerable_GetEnumerator() sealed = System::Collections::IEnumerable::GetEnumerator;

			/// <summary>
			/// Gets a specific X, Y or Z value depending on the index specified and the ordinate specified
			/// </summary>
			/// <param name="index"></param>
			/// <param name="ordinate"></param>
			/// <returns></returns>
			virtual double GetOrdinate(int index, Ordinates ordinate) sealed;

			/// <summary>
			/// Removes the specified ICoordinate from the list.
			/// </summary>
			/// <param name="item">An ICoordinate that should be removed from the list</param>
			/// <returns>Boolean, true if the item was successfully removed.</returns>
			virtual bool Remove(Coordinate ^item) sealed;

			/// <summary>
			/// Sets a specific X, Y or Z value depending on the index specified and the ordinate specified
			/// </summary>
			/// <param name="index"></param>
			/// <param name="ordinate"></param>
			/// <param name="value"></param>
			virtual void SetOrdinate(int index, Ordinates ordinate, double value) sealed;

			/// <summary>
			/// Copies all the members to an ICoordiante[] 
			/// </summary>
			/// <returns></returns>
			virtual array<Coordinate^> ^ToCoordinateArray() sealed;



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets an integer representing the number of ICoordinates currently stored in this list
			/// </summary>
			property int Count
			{
				virtual int get() sealed;
			}

			/// <summary>
			/// This always returns 0
			/// </summary>
			property int Dimension
			{
				virtual int get() sealed;
			}


			/// <summary>
			/// The CoordinateListSequence is not readonly
			/// </summary>
			property bool IsReadOnly
			{
				virtual bool get() sealed;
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
			/// This only works as long as an enumeration is not used on the CoordinateListSequence.
			/// Since ICoordinateSequence does not support a GetEnumerator object, as long as you
			/// are using an ICoordinateSequence interface, VersionID should work.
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
