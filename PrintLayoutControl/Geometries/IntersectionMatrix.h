#pragma once

#include "IIntersectionMatrix.h"
#include "Enums.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Geometries { ref class IIntersectionMatrix; } }

using namespace System;
using namespace System::Text;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>  
		/// A Dimensionally Extended Nine-Intersection Model (DE-9IM) matrix. This class
		/// can used to represent both computed DE-9IM's (like 212FF1FF2) as well as
		/// patterns for matching them (like T*T******). 
		/// Methods are provided to:
		/// Set and query the elements of the matrix in a convenient fashion
		/// convert to and from the standard string representation (specified in
		/// SFS Section 2.1.13.2).
		/// Test to see if a matrix matches a given pattern string.
		/// For a description of the DE-9IM, see the <see href="http://www.opengis.org/techno/specs.htm"/>OpenGIS Simple Features
		/// Specification for SQL.
		/// </summary>       
		public ref class IntersectionMatrix : IIntersectionMatrix
		{
			/// <summary>  
			/// Internal representation of this <c>IntersectionMatrix</c>.
			/// </summary>
		private:
			initonly array<Dimensions, 2> ^matrix;

			/// <summary>  
			/// Creates an <c>IntersectionMatrix</c> with <c>Null</c> location values.
			/// </summary>
		public:
			IntersectionMatrix();

			/// <summary>
			/// Creates an <c>IntersectionMatrix</c> with the given dimension
			/// symbols.
			/// </summary>
			/// <param name="elements">A string of nine dimension symbols in row major order.</param>
			IntersectionMatrix(String ^elements);

			/// <summary> 
			/// Creates an <c>IntersectionMatrix</c> with the same elements as
			/// <c>other</c>.
			/// </summary>
			/// <param name="other">An <c>IntersectionMatrix</c> to copy.</param>         
			IntersectionMatrix(IntersectionMatrix ^other);

			/// <summary> 
			/// Adds one matrix to another.
			/// Addition is defined by taking the maximum dimension value of each position
			/// in the summand matrices.
			/// </summary>
			/// <param name="im">The matrix to add.</param>        
			virtual void Add(IIntersectionMatrix ^im);

			/// <summary>  
			/// Returns true if the dimension value satisfies the dimension symbol.
			/// </summary>
			/// <param name="actualDimensionValue">
			/// A number that can be stored in the <c>IntersectionMatrix</c>
			/// . Possible values are <c>True, False, Dontcare, 0, 1, 2</c>.
			/// </param>
			/// <param name="requiredDimensionSymbol">
			/// A character used in the string
			/// representation of an <c>IntersectionMatrix</c>. Possible values
			/// are <c>T, F, * , 0, 1, 2</c>.
			/// </param>
			/// <returns>
			/// True if the dimension symbol encompasses
			/// the dimension value.        
			/// </returns>        
			static bool Matches(Dimensions actualDimensionValue, Char requiredDimensionSymbol);

			/// <summary>
			/// Returns true if each of the actual dimension symbols satisfies the
			/// corresponding required dimension symbol.
			/// </summary>
			/// <param name="actualDimensionSymbols">
			/// Nine dimension symbols to validate.
			/// Possible values are <c>T, F, * , 0, 1, 2</c>.
			/// </param>
			/// <param name="requiredDimensionSymbols">
			/// Nine dimension symbols to validate
			/// against. Possible values are <c>T, F, * , 0, 1, 2</c>.
			/// </param>
			/// <returns>
			/// True if each of the required dimension
			/// symbols encompass the corresponding actual dimension symbol.
			/// </returns>
			static bool Matches(String ^actualDimensionSymbols, String ^requiredDimensionSymbols);

			/// <summary>
			/// Changes the value of one of this <c>IntersectionMatrix</c>s
			/// elements.
			/// </summary>
			/// <param name="row">
			/// The row of this <c>IntersectionMatrix</c>,
			/// indicating the interior, boundary or exterior of the first <c>Geometry</c>
			/// </param>
			/// <param name="column">
			/// The column of this <c>IntersectionMatrix</c>,
			/// indicating the interior, boundary or exterior of the second <c>Geometry</c>
			/// </param>
			/// <param name="dimensionValue">
			/// The new value of the element
			/// </param>        
			virtual void Set(Locations row, Locations column, Dimensions dimensionValue);

			/// <summary>
			/// Changes the elements of this <c>IntersectionMatrix</c> to the
			/// dimension symbols in <c>dimensionSymbols</c>.
			/// </summary>
			/// <param name="dimensionSymbols">
			/// Nine dimension symbols to which to set this <c>IntersectionMatrix</c>
			/// s elements. Possible values are <c>{T, F, * , 0, 1, 2}</c>
			/// </param>
			virtual void Set(String ^dimensionSymbols) sealed;

			/// <summary>
			/// Changes the specified element to <c>minimumDimensionValue</c> if the
			/// element is less.
			/// </summary>
			/// <param name="row">
			/// The row of this <c>IntersectionMatrix</c>
			/// , indicating the interior, boundary or exterior of the first <c>Geometry</c>.
			/// </param>
			/// <param name="column">
			/// The column of this <c>IntersectionMatrix</c>
			/// , indicating the interior, boundary or exterior of the second <c>Geometry</c>.
			/// </param>
			/// <param name="minimumDimensionValue">
			/// The dimension value with which to compare the
			/// element. The order of dimension values from least to greatest is
			/// <c>True, False, Dontcare, 0, 1, 2</c>.
			/// </param>
			virtual void SetAtLeast(Locations row, Locations column, Dimensions minimumDimensionValue);

			/// <summary>
			/// If row >= 0 and column >= 0, changes the specified element to <c>minimumDimensionValue</c>
			/// if the element is less. Does nothing if row is smaller to 0 or column is smaller to 0.
			/// </summary>
			/// <param name="row"></param>
			/// <param name="column"></param>
			/// <param name="minimumDimensionValue"></param>
			virtual void SetAtLeastIfValid(Locations row, Locations column, Dimensions minimumDimensionValue);

			/// <summary>
			/// For each element in this <c>IntersectionMatrix</c>, changes the
			/// element to the corresponding minimum dimension symbol if the element is
			/// less.
			/// </summary>
			/// <param name="minimumDimensionSymbols"> 
			/// Nine dimension symbols with which to
			/// compare the elements of this <c>IntersectionMatrix</c>. The
			/// order of dimension values from least to greatest is <c>Dontcare, True, False, 0, 1, 2</c>.
			/// </param>
			virtual void SetAtLeast(String ^minimumDimensionSymbols);

			/// <summary>  
			/// Changes the elements of this <c>IntersectionMatrix</c> to <c>dimensionValue</c>.
			/// </summary>
			/// <param name="dimensionValue">
			/// The dimension value to which to set this <c>IntersectionMatrix</c>
			/// s elements. Possible values <c>True, False, Dontcare, 0, 1, 2}</c>.
			/// </param>         
			virtual void SetAll(Dimensions dimensionValue) sealed;

			/// <summary>
			/// Returns the value of one of this <c>IntersectionMatrix</c>s
			/// elements.
			/// </summary>
			/// <param name="row">
			/// The row of this <c>IntersectionMatrix</c>, indicating
			/// the interior, boundary or exterior of the first <c>Geometry</c>.
			/// </param>
			/// <param name="column">
			/// The column of this <c>IntersectionMatrix</c>,
			/// indicating the interior, boundary or exterior of the second <c>Geometry</c>.
			/// </param>
			/// <returns>The dimension value at the given matrix position.</returns>
			virtual Dimensions Get(Locations row, Locations column);

			/// <summary>
			/// See methods Get(int, int) and Set(int, int, int value)
			/// </summary>         
			property Dimensions default[Locations, Locations]
			{
				Dimensions get(Locations row, Locations column);
				void set(Locations row, Locations column, Dimensions value);
			}

			/// <summary>
			/// Returns <c>true</c> if this <c>IntersectionMatrix</c> is
			/// FF*FF****.
			/// </summary>
			/// <returns>
			/// <c>true</c> if the two <c>Geometry</c>s related by
			/// this <c>IntersectionMatrix</c> are disjoint.
			/// </returns>
			virtual bool IsDisjoint();

			/// <summary>
			/// Returns <c>true</c> if <c>isDisjoint</c> returns false.
			/// </summary>
			/// <returns>
			/// <c>true</c> if the two <c>Geometry</c>s related by
			/// this <c>IntersectionMatrix</c> intersect.
			/// </returns>
			virtual bool IsIntersects();

			/// <summary>
			/// Returns <c>true</c> if this <c>IntersectionMatrix</c> is
			/// FT*******, F**T***** or F***T****.
			/// </summary>
			/// <param name="dimensionOfGeometryA">The dimension of the first <c>Geometry</c>.</param>
			/// <param name="dimensionOfGeometryB">The dimension of the second <c>Geometry</c>.</param>
			/// <returns>
			/// <c>true</c> if the two <c>Geometry</c>
			/// s related by this <c>IntersectionMatrix</c> touch; Returns false
			/// if both <c>Geometry</c>s are points.
			/// </returns>
			virtual bool IsTouches(Dimensions dimensionOfGeometryA, Dimensions dimensionOfGeometryB);

			/// <summary>
			/// Returns <c>true</c> if this <c>IntersectionMatrix</c> is
			///  T*T****** (for a point and a curve, a point and an area or a line
			/// and an area) 0******** (for two curves).
			/// </summary>
			/// <param name="dimensionOfGeometryA">The dimension of the first <c>Geometry</c>.</param>
			/// <param name="dimensionOfGeometryB">The dimension of the second <c>Geometry</c>.</param>
			/// <returns>
			/// <c>true</c> if the two <c>Geometry</c>
			/// s related by this <c>IntersectionMatrix</c> cross. For this
			/// function to return <c>true</c>, the <c>Geometry</c>s must
			/// be a point and a curve; a point and a surface; two curves; or a curve
			/// and a surface.
			/// </returns>
			virtual bool IsCrosses(Dimensions dimensionOfGeometryA, Dimensions dimensionOfGeometryB);

			/// <summary>  
			/// Returns <c>true</c> if this <c>IntersectionMatrix</c> is
			/// T*F**F***.
			/// </summary>
			/// <returns><c>true</c> if the first <c>Geometry</c> is within the second.</returns>
			virtual bool IsWithin();

			/// <summary> 
			/// Returns <c>true</c> if this <c>IntersectionMatrix</c> is
			/// T*****FF*.
			/// </summary>
			/// <returns><c>true</c> if the first <c>Geometry</c> contains the second.</returns>
			virtual bool IsContains();

			/// <summary>
			/// Returns <c>true</c> if this <c>IntersectionMatrix</c> is <c>T*****FF*</c>
			/// or <c>*T****FF*</c> or <c>***T**FF*</c> or <c>****T*FF*</c>.
			/// </summary>
			/// <returns><c>true</c> if the first <c>Geometry</c> covers the second</returns>
			virtual bool IsCovers();

			/// <summary> 
			/// Returns <c>true</c> if this <c>IntersectionMatrix</c> is T*F**FFF*.
			/// </summary>
			/// <param name="dimensionOfGeometryA">The dimension of the first <c>Geometry</c>.</param>
			/// <param name="dimensionOfGeometryB">The dimension of the second <c>Geometry</c>.</param>
			/// <returns>
			/// <c>true</c> if the two <c>Geometry</c>
			/// s related by this <c>IntersectionMatrix</c> are equal; the
			/// <c>Geometry</c>s must have the same dimension for this function
			/// to return <c>true</c>.
			/// </returns>
			virtual bool IsEquals(Dimensions dimensionOfGeometryA, Dimensions dimensionOfGeometryB);

			/// <summary>
			/// Returns <c>true</c> if this <c>IntersectionMatrix</c> is
			///  T*T***T** (for two points or two surfaces)
			///  1*T***T** (for two curves).
			/// </summary>
			/// <param name="dimensionOfGeometryA">The dimension of the first <c>Geometry</c>.</param>
			/// <param name="dimensionOfGeometryB">The dimension of the second <c>Geometry</c>.</param>
			/// <returns>
			/// <c>true</c> if the two <c>Geometry</c>
			/// s related by this <c>IntersectionMatrix</c> overlap. For this
			/// function to return <c>true</c>, the <c>Geometry</c>s must
			/// be two points, two curves or two surfaces.
			/// </returns>
			virtual bool IsOverlaps(Dimensions dimensionOfGeometryA, Dimensions dimensionOfGeometryB);

			/// <summary> 
			/// Returns whether the elements of this <c>IntersectionMatrix</c>
			/// satisfies the required dimension symbols.
			/// </summary>
			/// <param name="requiredDimensionSymbols"> 
			/// Nine dimension symbols with which to
			/// compare the elements of this <c>IntersectionMatrix</c>. Possible
			/// values are <c>{T, F, * , 0, 1, 2}</c>.
			/// </param>
			/// <returns>
			/// <c>true</c> if this <c>IntersectionMatrix</c>
			/// matches the required dimension symbols.
			/// </returns>
			virtual bool Matches(String ^requiredDimensionSymbols);

			/// <summary>  
			/// Transposes this IntersectionMatrix.
			/// </summary>
			/// <returns>This <c>IntersectionMatrix</c> as a convenience,</returns>
			virtual IIntersectionMatrix ^Transpose();

			/// <summary>
			/// Returns a nine-character <c>String</c> representation of this <c>IntersectionMatrix</c>.
			/// </summary>
			/// <returns>
			/// The nine dimension symbols of this <c>IntersectionMatrix</c>
			/// in row-major order.
			/// </returns>
			virtual String ^ToString() override;


		};
	}
}
