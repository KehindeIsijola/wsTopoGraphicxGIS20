#pragma once
#include "/TopoGraphicxGIS20/PrintLayoutControl/Drawing/IFrame.h"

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
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/25/2008 8:49:44 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Drawing;

namespace TopoGraphicxGIS
{
	namespace Main
	{


		/// <summary>
		/// Global has some basic methods that may be useful in lots of places.
		/// </summary>
		public ref class Global sealed abstract
		{
			/// <summary>
			/// Gets a cool Highlight brush for highlighting things
			/// </summary>
			/// <param name="box">The rectangle in the box</param>
			/// <param name="selectionHighlight">The color to use for the higlight</param>
			/// <returns></returns>
		public:
			static Brush ^HighlightBrush(Rectangle ^box, Color ^selectionHighlight);

			/// <summary>
			/// Draws a rectangle with ever so slightly rounded edges.  Good for selection borders.
			/// </summary>
			/// <param name="g">The Graphics object</param>
			/// <param name="pen">The pen to draw with</param>
			/// <param name="rect">The rectangle to draw to.</param>
			static void DrawRoundedRectangle(Graphics ^g, Pen ^pen, Rectangle ^rect);

			/// <summary>
			/// Converts a double numeric value into the appropriate T data type.
			/// </summary>
			/// <typeparam name="T"></typeparam>
			/// <param name="value"></param>
			/// <returns></returns>
			generic<typename T>
			static T ConvertT(double value);

			/// <summary>
			/// Gets the type of a numeric veriable
			/// </summary>
			/// <typeparam name="T">The type to test against.</typeparam>
			/// <param name="variable">A variable to test (this can be default(T) for instance</param>
			/// <returns>The datatype</returns>
			generic<typename T>
			static Type ^GetNumericType(T variable);

			/// <summary>
			/// For Numeric types, this will 
			/// </summary>
			/// <typeparam name="T"></typeparam>
			/// <returns></returns>
			generic<typename T>
			static T MaximumValue();


			/// <summary>
			/// For Numeric types, this will 
			/// </summary>
			/// <typeparam name="T"></typeparam>
			/// <returns></returns>
			generic<typename T>
			static T MinimumValue();


			/// <summary>
			/// A static variable to access any and all frames in the project
			/// </summary>
			static List<IFrame^> ^ProjectMapFrames = gcnew List<IFrame^>();

			/// <summary>
			/// This attempts to convert a value into a byte.  If it fails, the byte will be 0.
			/// </summary>
			/// <param name="Expression">The expression (like a string) to convert.</param>
			/// <returns>A byte that is 0 if the test fails.</returns>
			static Byte GetByte(Object ^Expression);

			/// <summary>
			/// This attempts to convert a value into a double.  If it fails, the double will be double.NaN.
			/// </summary>
			/// <param name="expression">The expression (like a string) to convert.</param>
			/// <returns>A double that is double.NAN if the test fails.</returns>
			static double GetDouble(Object ^expression);

			/// <summary>
			/// This attempts to convert a value into a float.  If it fails, the float will be 0.
			/// </summary>
			/// <param name="expression">The expression (like a string) to convert.</param>
			/// <returns>A float that is 0 if the test fails.</returns>
			static float GetFloat(Object ^expression);


			/// <summary>
			/// This attempts to convert a value into an integer.  If it fails, it returns 0.
			/// </summary>
			/// <param name="expression">The expression to test</param>
			/// <returns>true if the value could be cast as a double, false otherwise</returns>
			static int GetInteger(Object ^expression);

			/// <summary>
			/// Obtains a system.Drawing.Rectangle based on the two points, using them as 
			/// opposite extremes for the rectangle.
			/// </summary>
			/// <param name="a">one corner point of the rectangle.</param>
			/// <param name="b">The opposing corner of the rectangle.</param>
			/// <returns>A System.Draing.Rectangle</returns>
			static Rectangle ^GetRectangle(System::Drawing::Point ^a, System::Drawing::Point ^b);


			/// <summary>
			/// This attempts to convert a value into a short.  If it fails, it returns 0.
			/// </summary>
			/// <param name="expression">The expression (like a string) to convert.</param>
			/// <returns>A short that is 0 if the test fails.</returns>
			static double GetShort(Object ^expression);

			/// <summary>
			/// Gets the string form of the number using culture settings
			/// </summary>
			/// <param name="Expression">The expression to obtain the string for</param>
			/// <returns>A string</returns>
			static String ^GetString(Object ^Expression);

			/// <summary>
			/// Tests an expression to see if it can be converted into a byte.
			/// </summary>
			/// <param name="Expression">The expression to test</param>
			/// <returns>true if the value could be cast as a double, false otherwise</returns>
			static bool IsByte(Object ^Expression);

			/// <summary>
			/// Tests an expression to see if it can be converted into a double.
			/// </summary>
			/// <param name="expression">The expression to test</param>
			/// <returns>true if the value could be cast as a double, false otherwise</returns>
			static bool IsDouble(Object ^expression);

			/// <summary>
			/// Tests an expression to see if it can be converted into a float.
			/// </summary>
			/// <param name="expression">The expression to test</param>
			/// <returns>true if the value could be cast as a double, false otherwise</returns>
			static bool IsFloat(Object ^expression);

			/// <summary>
			/// Tests an expression to see if it can be converted into an integer.
			/// </summary>
			/// <param name="expression">The expression to test</param>
			/// <returns>true if the value could be cast as an integer, false otherwise</returns>
			static bool IsInteger(Object ^expression);

			/// <summary>
			/// Tests an expression to see if it can be converted into a short.
			/// </summary>
			/// <param name="expression">The expression to test</param>
			/// <returns>true if the value could be cast as a double, false otherwise</returns>
			static bool IsShort(Object ^expression);

			/// <summary>
			/// An instance of Random that is created when needed and sits around so we don't keep creating new ones.
			/// </summary>
		private:
			static initonly Random ^DefaultRandom = gcnew Random();

			/// <summary>
			/// Returns a completely random opaque color.
			/// </summary>
			/// <returns>A random color.</returns>
		public:
			static Color ^RandomColor();

			/// <summary>
			/// This allows the creation of a transparent color with the specified opacity.
			/// </summary>
			/// <param name="opacity">A float ranging from 0 for transparent to 1 for opaque</param>
			/// <returns>A Color</returns>
			static Color ^RandomTranslucent(float opacity);

			/// <summary>
			/// This allows the creation of a transparent color with the specified opacity.
			/// </summary>
			/// <param name="opacity">A float ranging from 0 for transparent to 1 for opaque</param>
			/// <returns>A Color</returns>
			static Color ^RandomLightColor(float opacity);

			/// <summary>
			/// This allows the creation of a transparent color with the specified opacity.
			/// </summary>
			/// <param name="opacity">A float ranging from 0 for transparent to 1 for opaque</param>
			/// <returns>A Color</returns>
			static Color ^RandomDarkColor(float opacity);







			///  <summary>
			/// Converts a colour from HSL to RGB
			/// </summary>
			/// <remarks>Adapted from the algoritm in Foley and Van-Dam</remarks>
			/// <param name="hue">A double representing degrees ranging from 0 to 360 and is equal to the GetHue() on a Color structure.</param>
			/// <param name="brightness">A double value ranging from 0 to 1, where 0 is black and 1 is white.</param>
			/// <param name="saturation">A double value ranging from 0 to 1, where 0 is gray and 1 is fully saturated with color.</param>
			/// <returns>A Color structure with the equivalent hue saturation and brightness</returns>
			static Color ^ColorFromHSL(double hue, double saturation, double brightness);

			/// <summary>
			/// A Generic Safe Casting method that should simply exist as part of the core framework
			/// </summary>
			/// <typeparam name="T"></typeparam>
			/// <param name="obj"></param>
			/// <returns></returns>
			generic<typename T>
			static T SafeCastTo(Object ^obj);

			/// <summary>
			/// Uses the standard enum parsing, but returns it cast as the specified T parameter
			/// </summary>
			/// <typeparam name="T">The type of the enum to use</typeparam>
			/// <param name="text">The string to parse into a copy of the enumeration</param>
			/// <returns>an enumeration of the specified type</returns>
			generic<typename T>
			static T ParseEnum(String ^text);

		};
	}
}
