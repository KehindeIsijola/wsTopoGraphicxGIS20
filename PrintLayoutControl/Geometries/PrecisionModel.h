#pragma once

#include "Enums.h"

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
using namespace System::Diagnostics;

namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		/// <summary> 
		/// Specifies the precision model of the <c>Coordinate</c>s in a <c>Geometry</c>.
		/// In other words, specifies the grid of allowable
		/// points for all <c>Geometry</c>s.
		/// The <c>makePrecise</c> method allows rounding a coordinate to
		/// a "precise" value; that is, one whose
		/// precision is known exactly.
		/// Coordinates are assumed to be precise in geometries.
		/// That is, the coordinates are assumed to be rounded to the
		/// precision model given for the point.
		/// NTS input routines automatically round coordinates to the precision model
		/// before creating Geometries.
		/// All internal operations
		/// assume that coordinates are rounded to the precision model.
		/// Constructive methods (such as bool operations) always round computed
		/// coordinates to the appropriate precision model.
		/// Currently three types of precision model are supported:
		/// <para>
		/// Floating: represents full double precision floating point.
		/// This is the default precision model used in NTS
		/// FloatingSingle: represents single precision floating point.
		/// Fixed: represents a model with a fixed number of decimal places.
		/// </para>
		/// A Fixed Precision Model is specified by a scale factor.
		/// The scale factor specifies the grid which numbers are rounded to.
		/// Input coordinates are mapped to fixed coordinates according to the following
		/// equations:
		///  jtsPt.x = round( (inputPt.x * scale ) / scale
		///  jtsPt.y = round( (inputPt.y * scale ) / scale
		/// Coordinates are represented internally as double-precision values.
		/// Since .NET uses the IEEE-394 floating point standard, this
		/// provides 53 bits of precision. (Thus the maximum precisely representable
		/// integer is 9,007,199,254,740,992).
		/// NTS methods currently do not handle inputs with different precision models.
		/// </summary>
		[Serializable]
		public ref class PrecisionModel : IComparable
		{
		private:
			static constexpr int FloatingPrecisionDigits = 16;
			static constexpr int FloatingSinglePrecisionDigits = 6;
			static constexpr int FixedPrecisionDigits = 1;

			/// <summary>  
			/// The maximum precise value representable in a double. Since IEE754
			/// double-precision numbers allow 53 bits of mantissa, the value is equal to
			/// 2^53 - 1.  This provides <i>almost</i> 16 decimal digits of precision.
			/// </summary>
		public:
			static constexpr double MaximumPreciseValue = 9007199254740992.0;

			/// <summary>
			/// The type of PrecisionModel this represents.
			/// </summary>
		private:
			PrecisionModels modelType = safe_cast<PrecisionModels>(0);

			/// <summary> 
			/// The scale factor which determines the number of decimal places in fixed precision.
			/// </summary>
			double scale = 0;

			/// <summary> 
			/// Creates a <c>PrecisionModel</c> with a default precision
			/// of Floating.
			/// </summary>
		public:
			PrecisionModel();

			/// <summary>
			/// Creates a <c>PrecisionModel</c> that specifies
			/// an explicit precision model type.
			/// If the model type is Fixed the scale factor will default to 1.
			/// </summary>
			/// <param name="modelType">
			/// The type of the precision model.
			/// </param>
			PrecisionModel(PrecisionModels modelType);

			/// <summary>  
			/// Creates a <c>PrecisionModel</c> that specifies Fixed precision.
			/// Fixed-precision coordinates are represented as precise internal coordinates,
			/// which are rounded to the grid defined by the scale factor.        
			/// </summary>
			/// <param name="scale">
			/// Amount by which to multiply a coordinate after subtracting
			/// the offset, to obtain a precise coordinate
			/// </param>
			/// <param name="offsetX">Not used.</param>
			/// <param name="offsetY">Not used.</param>
			[Obsolete("Offsets are no longer supported, since internal representation is rounded floating point")]
			PrecisionModel(double scale, double offsetX, double offsetY);

			/// <summary>  
			/// Creates a <c>PrecisionModel</c> that specifies Fixed precision.
			/// Fixed-precision coordinates are represented as precise internal coordinates,
			/// which are rounded to the grid defined by the scale factor.
			/// </summary>
			/// <param name="scale">
			/// Amount by which to multiply a coordinate after subtracting
			/// the offset, to obtain a precise coordinate.
			/// </param>  
			PrecisionModel(double scale);

			/// <summary> 
			/// Copy constructor to create a new <c>PrecisionModel</c>
			/// from an existing one.
			/// </summary>
			/// <param name="pm"></param>
			PrecisionModel(PrecisionModel ^pm);

			/// <summary>
			/// Return HashCode.
			/// </summary>
			virtual int GetHashCode() override;


			/// <summary> 
			/// Tests whether the precision model supports floating point.
			/// </summary>
			/// <returns><c>true</c> if the precision model supports floating point.</returns>
			property bool IsFloating
			{
				virtual bool get();
			}

			/// <summary>
			/// Returns the maximum number of significant digits provided by this
			/// precision model.
			/// Intended for use by routines which need to print out precise values.
			/// </summary>
			/// <returns>
			/// The maximum number of decimal places provided by this precision model.
			/// </returns>
			property int MaximumSignificantDigits
			{
				virtual int get();
			}

			/// <summary>
			/// Returns the multiplying factor used to obtain a precise coordinate.
			/// This method is private because PrecisionModel is intended to
			/// be an immutable (value) type.
			/// </summary>
			/// <returns>    
			/// the amount by which to multiply a coordinate after subtracting
			/// the offset.
			/// </returns>
			property double Scale
			{
				virtual double get();
				virtual void set(double value);
			}

			/// <summary> 
			/// Gets the type of this PrecisionModel.
			/// </summary>
			/// <returns></returns>
			virtual PrecisionModels GetPrecisionModelType();

			/// <summary> 
			/// Returns the x-offset used to obtain a precise coordinate.
			/// </summary>
			/// <returns>
			/// The amount by which to subtract the x-coordinate before
			/// multiplying by the scale.
			/// </returns>
			[Obsolete("Offsets are no longer used")]
			property double OffsetX
			{
				virtual double get();
			}

			/// <summary> 
			/// Returns the y-offset used to obtain a precise coordinate.
			/// </summary>
			/// <returns> 
			/// The amount by which to subtract the y-coordinate before
			/// multiplying by the scale
			/// </returns>
			[Obsolete("Offsets are no longer used")]
			property double OffsetY
			{
				virtual double get();
			}

			/// <summary>  
			/// Sets <c>internal</c> to the precise representation of <c>external</c>.
			/// </summary>
			/// <param name="cexternal">The original coordinate.</param>
			/// <param name="cinternal">
			/// The coordinate whose values will be changed to the
			/// precise representation of <c>external</c>.
			/// </param>        
			[Obsolete("Use MakePrecise instead")]
			virtual void ToInternal(Coordinate ^cexternal, Coordinate ^cinternal);

			/// <summary>  
			/// Returns the precise representation of <c>external</c>.
			/// </summary>
			/// <param name="cexternal">The original coordinate.</param>
			/// <returns>
			/// The coordinate whose values will be changed to the precise
			/// representation of <c>external</c>
			/// </returns>
			[Obsolete("Use MakePrecise instead")]
			virtual Coordinate ^ToInternal(Coordinate ^cexternal);

			/// <summary>
			/// Returns the external representation of <c>internal</c>.
			/// </summary>
			/// <param name="cinternal">The original coordinate.</param>
			/// <returns>
			/// The coordinate whose values will be changed to the
			/// external representation of <c>internal</c>.
			/// </returns>
			[Obsolete("No longer needed, since internal representation is same as external representation")]
			virtual Coordinate ^ToExternal(Coordinate ^cinternal);

			/// <summary>  
			/// Sets <c>external</c> to the external representation of <c>internal</c>.
			/// </summary>
			/// <param name="cinternal">The original coordinate.</param>
			/// <param name="cexternal">
			/// The coordinate whose values will be changed to the
			/// external representation of <c>internal</c>.
			/// </param>
			[Obsolete("No longer needed, since internal representation is same as external representation")]
			virtual void ToExternal(Coordinate ^cinternal, Coordinate ^cexternal);

			/// <summary> 
			/// Rounds a numeric value to the PrecisionModel grid.
			/// Symmetric Arithmetic Rounding is used, to provide
			/// uniform rounding behaviour no matter where the number is
			/// on the number line.
			/// </summary>
			/// <param name="val"></param>
			virtual double MakePrecise(double val);

			/// <summary> 
			/// Rounds a Coordinate to the PrecisionModel grid.
			/// </summary>
			/// <param name="coord"></param>
			virtual void MakePrecise(Coordinate ^coord);



			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
			virtual String ^ToString() override;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="other"></param>
			/// <returns></returns>
			virtual bool Equals(Object ^other) override;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="obj1"></param>
			/// <param name="obj2"></param>
			/// <returns></returns>
			static bool operator == (PrecisionModel ^obj1, PrecisionModel ^obj2);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="obj1"></param>
			/// <param name="obj2"></param>
			/// <returns></returns>
			static bool operator != (PrecisionModel ^obj1, PrecisionModel ^obj2);

			/// <summary> 
			/// Compares this <c>PrecisionModel</c> object with the specified object for order.
			/// A PrecisionModel is greater than another if it provides greater precision.
			/// The comparison is based on the value returned by the
			/// {getMaximumSignificantDigits) method.
			/// This comparison is not strictly accurate when comparing floating precision models
			/// to fixed models; however, it is correct when both models are either floating or fixed.
			/// </summary>
			/// <param name="o">
			/// The <c>PrecisionModel</c> with which this <c>PrecisionModel</c>
			/// is being compared.
			/// </param>
			/// <returns>
			/// A negative integer, zero, or a positive integer as this <c>PrecisionModel</c>
			/// is less than, equal to, or greater than the specified <c>PrecisionModel</c>.
			/// </returns>
			virtual int CompareTo(Object ^o);
		};
	}
}
