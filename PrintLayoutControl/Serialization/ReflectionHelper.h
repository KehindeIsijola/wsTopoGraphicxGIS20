#pragma once

using namespace System;
using namespace System::Collections::Generic;
using namespace System::IO;
//using namespace System::Linq;
using namespace System::Reflection;

namespace TopoGraphicxGIS
{
	namespace Serialization
	{
		/// <summary>
		/// A set of utilities to automate some common reflection tasks.
		/// </summary>
		public ref class ReflectionHelper sealed abstract
		{
			/// <summary>
			/// Searches the entire folder tree beginning at the entry assembly path for types that derive from the specified type.
			/// </summary>
			/// <typeparam name="T">The base class/interface type</typeparam>
			/// <returns>A list of all types found in the search.</returns>
		public:
			generic<typename T>
			static IEnumerable<Type^> ^FindDerivedClasses();

			/// <summary>
			/// Searches the entire folder tree beginning at the entry assembly path for types that derive from the specified type.
			/// </summary>
			/// <param name="baseType">The base class/interface type.</param>
			/// <returns>A list of all types found in the search.</returns>
			static IEnumerable<Type^> ^FindDerivedClasses(Type ^baseType);

			/// <summary>
			/// Full path of the main EXE file including the main EXE file
			/// </summary>
		private:
			static property String ^ExecutablePath
			{
				String ^get();
			}
		};
	}
}
