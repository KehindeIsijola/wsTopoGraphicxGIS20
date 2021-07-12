#pragma once

#include "IRectangle.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Interfaces Alpha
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
// The Initial Developer of this Original Code is Ted Dunsford. Created in August, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>
		/// Defines a rectangular region of the 2D coordinate plane.
		/// It is often used to represent the bounding box of a <c>Geometry</c>,
		/// e.g. the minimum and maximum x and y values of the <c>Coordinate</c>s.
		/// Notice that Envelopes support infinite or half-infinite regions, by using the values of
		/// <c>Double.PositiveInfinity</c> and <c>Double.NegativeInfinity</c>.
		/// When Envelope objects are created or initialized,
		/// the supplies extent values are automatically sorted into the correct order.    
		/// </summary>
		[TypeConverter(ExpandableObjectConverter::typeid)]
		public interface class IEnvelope /*: ICloneable*/
		{
			#pragma region Methods



			/// <summary>
			/// Creates a copy of the current envelope.
			/// </summary>
			/// <returns>An IEnvelope Interface that is a duplicate of this envelope</returns>
		public:
		//	System::Oblect ^Clone();



			#pragma region Init

			/// <summary>
			/// Because the envelope class attempts to protect users from accidentally manipulating
			/// the minimum/maximum conditions in an undesirable way, the init method should effectively
			/// initialize the existing envelope based on the new coordinates.  This is how values
			/// are "Set" for the envelope.  It is expected that this method will do a check
			/// to prevent larger values from being assigned to "maximum".
			/// </summary>
			/// <param name="p1">The first coordinate to test</param>
			/// <param name="p2">the second coordinate to test</param>
			void Init(Coordinate ^p1, Coordinate ^p2);


			#pragma endregion


			/// <summary>
			/// Sets maxx to a value less than minx
			/// usually, maxx = -1 and minx = 0, maxy = -1 and miny = 0
			/// </summary>
			void SetToNull();



			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// This is a coordinate defining the minimum bound in any number of dimensions
			/// as controlled by NumOrdinates.
			/// </summary>
			property Coordinate ^Minimum{Coordinate ^get();}

			/// <summary>
			/// This is a coordinate defining the maximum bound in any number of dimensions
			/// as controlled by NumOrdinates.
			/// </summary>
			property Coordinate ^Maximum{Coordinate ^get();}


			/// <summary>
			/// Gets the number of ordinates that define both coordinates of this envelope.
			/// </summary>
			property int NumOrdinates{int get();}


			/// <summary>
			/// Gets or sets the difference between the maximum and minimum y values.
			/// Setting this will change only the minimum Y value, leaving the Top alone
			/// </summary>
			/// <returns>max y - min y, or 0 if this is a null <c>Envelope</c>.</returns>
			property double Height 
			{
				double get(); 
				void set(double value); 
			}

			/// <summary>
			/// Gets or Sets the difference between the maximum and minimum x values.
			/// Setting this will change only the Maximum X value, and leave the minimum X alone
			/// </summary>
			/// <returns>max x - min x, or 0 if this is a null <c>Envelope</c>.</returns>
			property double Width 
			{
				double get(); 
				void set(double value); 
			}


			/// <summary>
			/// In the precedent set by controls, envelopes support an X value and a width.
			/// The X value represents the Minimum.X coordinate for this envelope.
			/// </summary>
			property double X 
			{
				double get(); 
				void set(double value); 
			}

			/// <summary>
			/// In the precedent set by controls, envelopes support a Y value and a height.
			/// the Y value represents the Top of the envelope, (Maximum.Y) and the Height
			/// represents the span between Maximum and Minimum Y.
			/// </summary>
			property double Y 
			{
				double get(); 
				void set(double value); 
			}



			/// <summary>
			/// Returns <c>true</c> if this <c>Envelope</c> is a "null" envelope.
			/// </summary>
			/// <returns>
			/// <c>true</c> if this <c>Envelope</c> is uninitialized
			/// or is the envelope of the empty point.  This is usually defined
			/// as having a maxx less than a minx, like maxx = -1 and minx = 0.
			/// </returns>
			property bool IsNull{bool get();}


			#pragma endregion


			#pragma region Events
			/// <summary>
			/// Occurs when there is a basic change in the envelope.
			/// </summary>
			event EventHandler ^EnvelopeChanged;

			#pragma endregion


		};
	}
}
