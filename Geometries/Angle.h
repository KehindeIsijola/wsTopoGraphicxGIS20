#pragma once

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
namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>
		/// A geometric angle mesured in degrees or radians
		/// the angle will wrap around, so setting larger values will
		/// result in an appropriate angle.
		/// </summary>
		public value class Angle
		{
			#pragma region Variables
			/// <summary>
			/// The value of 3.14159 or whatever from Math.PI
			/// </summary>
		public:
			static constexpr double PI = Math::PI;
		private:
			double _rad = 0;
			#pragma endregion

			#pragma region Constructors
			/// <summary>
			/// Creates a new instance of an angle with the Radians specified
			/// </summary>
			/// <param name="Radians">The angle in radians</param>
		public:
			Angle(double Radians);

			#pragma endregion

			#pragma region Properties
			/// <summary>
			/// Gets or sets the angle in degrees, ranging from -360 to 360
			/// </summary>
			property double Degrees
			{
				double get();
				void set(double value);
			}
			/// <summary>
			/// Gets or sets the angle in degrees ranging from 0 to 360
			/// </summary>
			property double Degrees_Pos
			{
				double get();
				void set(double value);
			}
			/// <summary>
			/// Only allows values from -2PI to 2PI.
			/// </summary>
			property double Radians
			{
				double get();
				void set(double value);
			}
			#pragma endregion

			#pragma region Methods
			/// <summary>
			/// Returns a new instance of the Angle class with the same angle as this object.
			/// </summary>
			/// <returns>Angle which has the same values</returns>
			Angle Copy();
			/// <summary>
			/// False for anything that is not an angle.
			/// Tests two angles to see if they have the same value.
			/// </summary>
			/// <param name="obj">An object to test.</param>
			/// <returns>Boolean, true if the angles have the same value.</returns>
			virtual bool Equals(Object ^obj) override;
			/// <summary>
			/// Gets a hash code 
			/// </summary>
			/// <returns>Int hash code</returns>
			virtual int GetHashCode() override;
			#pragma endregion

			#pragma region ---------------------- Operators ---------------------------
			/// <summary>
			/// Returns a new angle object with an angle of Value in radians
			/// </summary>
			/// <param name="Value">The double value indicating the angle</param>
			/// <returns>An Angle structure with the specified value</returns>
			static explicit operator Angle(double Value);
			/// <summary>
			/// Returns a double specifying the radian value of the angle
			/// </summary>
			/// <param name="Value">The angle structure to determine the angle of</param>
			/// <returns>A Double with the angle in radians</returns>
			static explicit operator double(Angle Value);

			/// <summary>
			/// Returns true if the two angles are equal to each other.
			/// </summary>
			/// <param name="A">An angle to compare</param>
			/// <param name="B">A second angle.</param>
			/// <returns>Boolean, true if they are equal.</returns>
			static bool operator == (Angle A, Angle B);
			/// <summary>
			/// Returns true if the two angles are equal to each other.
			/// </summary>
			/// <param name="A">An angle to compare</param>
			/// <param name="B">A second angle.</param>
			/// <returns>Boolean, true if they are equal.</returns>
			static bool operator != (Angle A, Angle B);

			/// <summary>
			/// Returns the sum of the two angles, cycling if greater than 2 pi.
			/// </summary>
			/// <param name="A">An angle to add</param>
			/// <param name="B">A second angle to add</param>
			/// <returns>A new Angle structure equal to the sum of the two angles</returns>
			static Angle operator + (Angle A, Angle B);

			/// <summary>
			/// Returns the difference of two angles.
			/// </summary>
			/// <param name="A">An angle to subtract from</param>
			/// <param name="B">The angle to subtract</param>
			/// <returns>A new angle structure with a sum equal to the two angles</returns>
			static Angle operator - (Angle A, Angle B);
			/// <summary>
			/// Divides angle A by angle B
			/// </summary>
			/// <param name="A">An angle to divide</param>
			/// <param name="B">An angle to divide into A</param>
			/// <returns>A new angle with the quotient of the division</returns>
			static Angle operator / (Angle A, Angle B);
			/// <summary>
			/// Multiplies angle A by Angle B.
			/// </summary>
			/// <param name="A">An angle to multiply</param>
			/// <param name="B">A second angle to multiply.</param>
			/// <returns>A new angle with the product of the two angles.</returns>
			static Angle operator * (Angle A, Angle B);

			#pragma endregion

			#pragma region -------------------- TRIG OVERLOADS -------------------------

			/// <summary>
			/// Returns the mathematical Cos of the angle specified
			/// </summary>
			/// <param name="Value">The Angle to find the cosign of</param>
			/// <returns>Double, the cosign of the angle specified</returns>
			static double Cos(Angle Value);
			/// <summary>
			/// Returns the mathematical Sin of the angle specified
			/// </summary>
			/// <param name="Value">The Angle to find the Sin of</param>
			/// <returns>Double, the Sin of the Angle</returns>
			static double Sin(Angle Value);
			/// <summary>
			/// Returns the mathematical Tan of the angle specified
			/// </summary>
			/// <param name="Value">The Angle to find the Tan of</param>
			/// <returns>Double, the Tan of the Angle</returns>
			static double Tan(Angle Value);
			/// <summary>
			/// Returns the mathematical ATan of the value specified
			/// </summary>
			/// <param name="Value">The Double to find the ATan of</param>
			/// <returns>Angle, the ATan of the Value specified</returns>
			static Angle ATan(double Value);
			/// <summary>
			/// Returns the mathematical ACos of the value specified
			/// </summary>
			/// <param name="Value">The Double to find the ACos of</param>
			/// <returns>Angle, the ACos of the Value specified</returns>
			static Angle ACos(double Value);
			/// <summary>
			/// Returns the mathematical ASin of the value specified
			/// </summary>
			/// <param name="Value">The Double to find the ASin of</param>
			/// <returns>Angle, the ASin of the Value specified</returns>
			static Angle ASin(double Value);


			#pragma endregion
		};

	}
}
