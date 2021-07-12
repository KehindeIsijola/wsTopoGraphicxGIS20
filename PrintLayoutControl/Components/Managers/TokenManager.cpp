#include "TokenManager.h"
#include "PluginToken.h"
#include "PluginAttribute.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::IO;
using namespace System::Reflection;
using namespace TopoGraphicxGIS::PluginInterfaces;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		void TokenManager::UpdateStore()
		{
			_tokens = gcnew List<PluginToken^>();
			for each (String ^directory in Directories)
			{
				UpdateDirectory(directory);
			}
		}

generic<typename TPlugin> where TPlugin: ref class
		List<TPlugin> ^TokenManager::GetPlugins()
		{
			List<TPlugin> ^result = gcnew List<TPlugin>();
			for each (PluginToken ^token in _tokens)
			{
				if (dynamic_cast<TPlugin>(token->PluginType) != nullptr)
				{
					result->Add(token->CreateInstance<TPlugin>());
				}
			}
			return result;
		}

		void TokenManager::UpdateDirectory(String ^directoryPath)
		{

			String ^actualDir = directoryPath;
			if (Directory::Exists(directoryPath) == false)
			{
				actualDir = Path::GetDirectoryName(Assembly::GetCallingAssembly()->Location) + Path::DirectorySeparatorChar + directoryPath;
				if (Directory::Exists(actualDir) == false)
				{
					return;
				}
			}
			array<String^> ^files = Directory::GetFiles(actualDir, "*.dll", SearchOption::AllDirectories);
			for each (String ^path in files)
			{
				UpdateAssembly(path);
			}

		}

		void TokenManager::UpdateAssembly(String ^assemblyPath)
		{
			if (_tokens == nullptr)
			{
				_tokens = gcnew List<PluginToken^>();
			}
			if (Path::GetExtension(assemblyPath) != ".dll")
			{
				return;
			}
			if (assemblyPath->Contains("Interop"))
			{
				return;
			}
			if (assemblyPath->Contains("TopoGraphicxGIS.dll"))
			{
				return;
			}

			try
			{
				try
				{
					AssemblyName::GetAssemblyName(assemblyPath);
				}
				catch (BadImageFormatException ^e1)
				{
					System::Diagnostics::Debug::WriteLine("Skipping non .Net library: " + assemblyPath);
					return;
				}
				Assembly ^asm_Renamed = Assembly::LoadFrom(assemblyPath);
				auto attributes = asm_Renamed->GetCustomAttributes(TopoGraphicxGISPluginAssembly::typeid, false);
				if (attributes->Length == 0)
				{
					return; // don't bother with a dll unless it marks itself as a MW plugin assembly
				}
				array<Type^> ^classes = asm_Renamed->GetTypes();
				try
				{
					for each (Type ^cls in classes)
					{
						if (cls->ContainsGenericParameters || !cls->IsClass || cls->IsAbstract)
						{
							continue;
						}
						if (cls->IsCOMObject && Type::GetType("Mono.Runtime") != nullptr)
						{
							System::Diagnostics::Debug::WriteLine("Mono cannot work with COM objects.");
							break; // if one is a com object, they will all be
						}
						array<Object^> ^atts = cls->GetCustomAttributes(TopoGraphicxGISPluginAttribute::typeid, true);
						if (atts->Length == 0)
						{
							continue;
						}
						_tokens->Add(gcnew PluginToken(dynamic_cast<TopoGraphicxGISPluginAttribute^>(atts[0]), assemblyPath, cls));
					}
				}
				catch (Exception ^ex)
				{
					System::Diagnostics::Debug::WriteLine(ex->ToString());
				}
			}
			catch (Exception ^ex2)
			{
				System::Diagnostics::Debug::WriteLine(ex2->ToString());
			}

		}

		List<String^> ^TokenManager::Assemblies::get()
		{
			return _assembly;
		}

		void TokenManager::Assemblies::set(List<String^> ^value)
		{
			_assembly = value;
		}

		List<String^> ^TokenManager::Directories::get()
		{
			return _directory;
		}

		void TokenManager::Directories::set(List<String^> ^value)
		{
			_directory = value;
		}

		List<PluginToken^> ^TokenManager::Tokens::get()
		{
			return _tokens;
		}
	}
}
