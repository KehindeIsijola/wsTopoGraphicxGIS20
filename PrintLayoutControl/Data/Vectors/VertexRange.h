#pragma once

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/17/2009 9:05:41 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Data
	{


		/// <summary>
		/// RangeIndex
		/// </summary>
		public ref class VertexRange : IEnumerable<array<double>^>
		{
			// Even though it is normally taboo to allow for public fields, for performance they will be
			// much faster than working through property accessors.

			/// <summary>
			/// The integer index of the first vertex included in this range
			/// </summary>
		public:
			int StartIndex = 0;

			/// <summary>
			/// the integer index of the last vertex included in this range
			/// </summary>
			int EndIndex = 0;





			#pragma region Enumerator

			/// <summary>
			/// The enumerator is here to provide an easy method for cycling vertex values
			/// in each range.  This sort of defeats the point because it adds
			/// two method calls for advancing each step (one to MoveNext and one to
			/// access the property.  The whole point of loading everything
			/// into a single array of vertices in the first place is to avoid
			/// property accessors slowing down the process.  However, it's here
			/// if someone wants it.
			/// </summary>
		public:
			ref class VertexRangeEnumerator : IEnumerator<array<double>^>
			{
			private:
				array<array<double>^> ^_vertices;
				int _start = 0;
				int _end = 0;
				array<double> ^_current;
				int _index = 0;
				/// <summary>
				/// Creates a new instance of the VertexRangeEnumerator
				/// </summary>
				/// <param name="vertices">The vertices to create</param>
				/// <param name="start">The integer index of the first included vertex </param>
				/// <param name="end">The integer index of the last included vertex</param>
			public:
				VertexRangeEnumerator(array<array<double>^> ^vertices, int start, int end);

				#pragma region IEnumerator<double[]> Members

				/// <summary>
				/// Gets the current value.
				/// </summary>
				property array<double> ^Current
				{
					array<double> ^get();
				}
				property Object ^System_Collections_IEnumerator_Current
				{
					virtual Object ^get() sealed = System::Collections::IEnumerator::Current::get;
				}

				#pragma endregion

				#pragma region IDisposable Members
				/// <summary>
				/// This does nothing
				/// </summary>
				~VertexRangeEnumerator();

				#pragma endregion

				#pragma region IEnumerator Members


				/// <summary>
				/// Advances the enumerator to the next position
				/// </summary>
				/// <returns></returns>
				virtual bool MoveNext() sealed;

				/// <summary>
				/// Resets this enumerator to the beginning of the range of vertices
				/// </summary>
				virtual void Reset() sealed;

				#pragma endregion
			};

			#pragma endregion


			#pragma region Private Variables

			// Internally keep track of the vertices array.
		private:
			array<array<double>^> ^_vertices;
			int _numVertices = 0;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of RangeIndex
			/// </summary>
			/// <param name="allVertices">An array of all the vertex locations</param>
			/// <param name="startIndex">The starting index of the vertices in this range</param>
		public:
			VertexRange(array<array<double>^> ^allVertices, int startIndex);

			#pragma endregion


			/// <summary>
			/// Gets an enumerator.  This exists to make it easier to cycle values,
			/// but in truth should not be used because it re-adds the property accessor
			/// which slows down the data access, which is the whole point of putting
			/// all the vertices into a jagged array of doubles in the first place.
			/// </summary>
			/// <returns></returns>
			virtual IEnumerator<array<double>^> ^GetEnumerator() sealed;
			virtual System::Collections::IEnumerator ^System_Collections_IEnumerable_GetEnumerator() sealed = System::Collections::IEnumerable::GetEnumerator;

			/// <summary>
			/// Gets or sets the number of vertices.  This will also set the EndIndex
			/// relative to the start position.
			/// </summary>
			property int NumVertices
			{
				int get();
				void set(int value);
			}




		};
	}
}
