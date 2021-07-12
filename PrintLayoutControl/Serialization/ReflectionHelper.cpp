#include "ReflectionHelper.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::IO;
//using namespace System::Linq;
using namespace System::Reflection;
namespace TopoGraphicxGIS
{
	namespace Serialization
	{

generic<typename T>
		IEnumerable<Type^> ^ReflectionHelper::FindDerivedClasses()
		{
			return FindDerivedClasses(T::typeid);
		}

		IEnumerable<Type^> ^ReflectionHelper::FindDerivedClasses(Type ^baseType)
		{
			List<Type^> ^result = gcnew List<Type^>();

			auto dlls = Directory::GetFiles(Path::GetDirectoryName(ExecutablePath), "*.dll", SearchOption::AllDirectories);

			for each (String ^assemblyPath in dlls)
			{
				Assembly ^assembly;

				try
				{
					assembly = Assembly::LoadFrom(assemblyPath);
				}
				catch (BadImageFormatException ^e1)
				{
					// This is not a problem, we just need to ignore these native assemblies
					continue;
				}

				try
				{
					if (baseType->IsGenericTypeDefinition)
					{
//C# TO C++ CONVERTER TODO TASK: Lambda expressions and anonymous methods are not converted by C# to C++ Converter if local variables of the outer method are referenced within the anonymous method:
						result->AddRange(assembly->GetTypes()->Where((t) =>
						{
							return t::BaseType != nullptr && t::BaseType->IsGenericType && t::BaseType->GetGenericTypeDefinition()->Equals(baseType);
						}));
					}
					else
					{
//C# TO C++ CONVERTER TODO TASK: Lambda expressions and anonymous methods are not converted by C# to C++ Converter if local variables of the outer method are referenced within the anonymous method:
						result->AddRange(assembly->GetTypes()->Where((t) =>
						{
							return !t->Equals(baseType) && baseType->IsAssignableFrom(t);
						}));
					}
				}
				catch (Exception ^e2)
				{
					continue;
				}
			}

			return result;
		}

		String ^ReflectionHelper::ExecutablePath::get()
		{
			Assembly ^assembly = Assembly::GetEntryAssembly();
			if (assembly != nullptr)
			{
				return assembly->Location;
			}

			return Directory::GetCurrentDirectory();
		}
	}
}
