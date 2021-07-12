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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/29/2009 1:01:44 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Main;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// RandomEM
		/// </summary>
		public ref class RandomEM sealed abstract
		{
			/// <summary>
			/// Generates a boolean at random from this generator.
			/// </summary>
			/// <param name="generator">THe random class that generates the random content.</param>
			/// <returns>A boolean that has equal probability of being on or off.</returns>
		public:
			static bool NextBool(Random ^generator);

			/// <summary>
			/// Extends the Random class to also allow it to generate random colors
			/// </summary>
			/// <param name="generator">This random number generator</param>
			static Color ^NextColor(Random ^generator);

			/// <summary>
			/// Generates a floating point value from 0 to 1
			/// </summary>
			/// <param name="generator">The random class to extend</param>
			/// <returns>A new randomly created floating point value from 0 to 1</returns>
			static float NextFloat(Random ^generator);

			/// <summary>
			/// Generates a random floating point value from 0 to the specified extremeValue, which can
			/// be either positive or negative.
			/// </summary>
			/// <param name="generator">This random class</param>
			/// <param name="extremeValue">The floating point maximum for the number being calculated</param>
			/// <returns>A value ranging from 0 to ma</returns>
			static float NextFloat(Random ^generator, float extremeValue);

			/// <summary>
			/// Calculates a random floating point value that ranges between (inclusive) the specified minimum and maximum values.
			/// </summary>
			/// <param name="generator">The random class to generate the random value</param>
			/// <param name="minimum">The floating point maximum</param>
			/// <param name="maximum">The floating point minimum</param>
			/// <returns>A floating point value that is greater than or equal to the minimum and less than or equal to the maximum</returns>
			static float NextFloat(Random ^generator, float minimum, float maximum);

			/// <summary>
			/// Given any enumeration of type T, this will return a random instance of that enumeration
			/// </summary>
			/// <typeparam name="T">The type of the enumeration</typeparam>
			/// <param name="generator">This random generator</param>
			/// <returns>The T type to generate</returns>
			generic<typename T>
			static T NextEnum(Random ^generator);


			/// <summary>
			/// Generates an array of boolean values that ranges from minLength to maxLength
			/// </summary>
			/// <param name="generator">The Random class for generating random values</param>
			/// <param name="minLength">THe minimum length of the array</param>
			/// <param name="maxLength">The maximum length of the array</param>
			/// <returns>An array of boolean values.</returns>
			static array<bool> ^NextBoolArray(Random ^generator, int minLength, int maxLength);


		};
	}
}
