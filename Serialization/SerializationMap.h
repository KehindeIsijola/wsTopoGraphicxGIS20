#pragma once

#include "SerializationMapEntry.h"
#include "ReflectionHelper.h"
#include "SerializeAttribute.h"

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
// The Initial Developer of this Original Code is Darrel Brown. Created 9/10/2009
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Diagnostics;
using namespace System::Linq;
using namespace System::Linq::Expressions;
using namespace System::Reflection;

namespace TopoGraphicxGIS
{
	namespace Serialization
	{
		/// <summary>
		/// This class stores the reflected data required for serialization.
		/// </summary>
		template<>
		public ref class SerializationMap<void>
		{
			/// <summary>
			/// The type that this serialization map instance is associated with.
			/// </summary>
		public:
			property Type ^ForType;

		private:
			static initonly Dictionary<Type^, SerializationMap^> ^_typeToSerializationMap = gcnew Dictionary<Type^, SerializationMap^>();

			initonly List<SerializationMapEntry^> ^_memberInfos = gcnew List<SerializationMapEntry^>();

			#pragma region Static Members

			/// <summary>
			/// The static constructor creates a dictionary that maps an object type to a specific SerializationMap instance.
			/// </summary>
			static SerializationMap()
			{
				auto mapTypes = ReflectionHelper::FindDerivedClasses(SerializationMap::typeid);

				for each (auto type in mapTypes)
				{
					SerializationMap<void> ^mapInstance;

					try
					{
						mapInstance = safe_cast<SerializationMap^>(type->Assembly->CreateInstance(type->FullName));
					}
					catch (...)
					{
						continue;
					}

					if (mapInstance != nullptr)
					{
						_typeToSerializationMap[mapInstance->ForType] = mapInstance;
					}
				}
			}

			/// <summary>
			/// This overload is used for objects that are marked with the <see cref="SerializeAttribute"/>.
			/// </summary>
			/// <param name="type">The type to generate a <c>SerializationMap</c> for.</param>
			/// <returns>A new serialization map that can be used to serialize the given type.</returns>
		public:
			static SerializationMap<void> ^FromType(Type ^type)
			{
				auto cachedMap = GetCachedSerializationMap(type);
				if (cachedMap != nullptr)
				{
					return cachedMap;
				}

				return gcnew SerializationMap(type);
			}

		private:
			static SerializationMap<void> ^GetCachedSerializationMap(Type ^type)
			{
				// Try to find a cached instance first
				if (_typeToSerializationMap->ContainsKey(type))
				{
					return _typeToSerializationMap[type];
				}

				return nullptr;
			}

			#pragma endregion

			/// <summary>
			/// Creates a new instance of the SerializationMap class.
			/// </summary>
			/// <param name="forType">The type associated with this SerializationMap.</param>
		protected:
			SerializationMap(Type ^forType)
			{
				ForType = forType;
				FindSerializableMembers(forType);

				// Update the mapping dictionary
				_typeToSerializationMap[forType] = this;
			}

			/// <summary>
			/// The forward method that will serialize a property or field with the specified name.
			/// The name does not have to be the same as the name of the member.
			/// </summary>
			/// <param name="memberInfo">The property or field information to serialize</param>
			/// <param name="name">The name to remove</param>
			/// <returns>The Serialization Map Entry created by the serialize method</returns>
			SerializationMapEntry ^Serialize(MemberInfo ^memberInfo, String ^name)
			{
				SerializationMapEntry ^result = gcnew SerializationMapEntry(memberInfo, gcnew SerializeAttribute(name));
				_memberInfos->Add(result);
				return result;
			}

		private:
			void FindSerializableMembers(Type ^type)
			{
				FindPrivateSerializableMembers(type);
				FindPublicSerializableMemebers(type);
			}

			void FindSerializableProperties(Type ^type, BindingFlags bindingFlags)
			{
				AddSerializableMembers(type->GetProperties(bindingFlags));
			}

			void FindSerializableFields(Type ^type, BindingFlags bindingFlags)
			{
				AddSerializableMembers(type->GetFields(bindingFlags)->Where(AnonymousMethod1).Cast<MemberInfo^>());
			}
                
				void AnonymousMethod1(Object ^fi)
				{
					!fi->IsInitOnly;
				}

			void AddSerializableMembers(IEnumerable<MemberInfo^> ^members)
			{
				for each (auto memberInfo in members)
				{
					auto attribute = memberInfo->GetCustomAttributes(SerializeAttribute::typeid, true)->Cast<SerializeAttribute^>().FirstOrDefault();
					MemberInfo ^info = memberInfo;
//C# TO C++ CONVERTER TODO TASK: Lambda expressions and anonymous methods are not converted by C# to C++ Converter if local variables of the outer method are referenced within the anonymous method:
					if (attribute != nullptr && !_memberInfos->Any((mi) =>
					{
						return mi::Member->Name == info->Name && mi::Member->DeclaringType == info->DeclaringType && mi::Member->MemberType == info->MemberType;
					}))
					{
						_memberInfos->Add(gcnew SerializationMapEntry(memberInfo, attribute));
					}
				}
			}

			void FindPrivateSerializableMembers(Type ^type)
			{
				Type ^baseType = type->BaseType;

				Stack<Type^> ^typesToSerialize = gcnew Stack<Type^>();
				typesToSerialize->Push(type);

				while (baseType != nullptr && !baseType->Equals(Object::typeid))
				{
					typesToSerialize->Push(baseType);
					baseType = baseType->BaseType;
				}

				while (typesToSerialize->Count > 0)
				{
					type = typesToSerialize->Pop();
					FindSerializableFields(type, BindingFlags::Instance | BindingFlags::NonPublic);
					FindSerializableProperties(type, BindingFlags::Instance | BindingFlags::NonPublic);
				}
			}

			void FindPublicSerializableMemebers(Type ^type)
			{
				FindSerializableFields(type, BindingFlags::Instance | BindingFlags::Public | BindingFlags::FlattenHierarchy);
				FindSerializableProperties(type, BindingFlags::Instance | BindingFlags::Public | BindingFlags::FlattenHierarchy);
			}

			/// <summary>
			/// The members that participate in serialization.
			/// </summary>
		public:
			property List<SerializationMapEntry^> ^Members
			{
				List<SerializationMapEntry^> ^get()
				{
					return _memberInfos;
				}
			}
		};

		/// <summary>
		/// Generic type used to make creating custom mappings a little bit easier.
		/// </summary>
		/// <typeparam name="T">The type that this map will be associated with.</typeparam>
		generic<typename T>
		public ref class SerializationMap : SerializationMap
		{
			/// <summary>
			/// Constructs a new instance of the generic SerializationMap class
			/// </summary>
		protected:
			SerializationMap() : SerializationMap(T::typeid)
			{
			}

			/// <summary>
			/// Specifies that a field or property should be serialize
			/// </summary>
			/// <param name="expression">An expression that will yield a <see cref="MemberInfo"/>.</param>
			/// <param name="name">The name to use when serializing this member.</param>
			/// <returns>A <see cref="SerializationMapEntry"/> representing the member specified by <paramref name="expression"/>.</returns>
			SerializationMapEntry ^Serialize(Expression<Func<T, Object^>^> ^expression, String ^name)
			{
				MemberExpression ^memberExpression = nullptr;

				if (expression->Body->NodeType == ExpressionType::Convert)
				{
					memberExpression = dynamic_cast<MemberExpression^>((safe_cast<UnaryExpression^>(expression->Body))->Operand);
				}
				else if (expression->Body->NodeType == ExpressionType::MemberAccess)
				{
					memberExpression = dynamic_cast<MemberExpression^>(expression->Body);
				}

				if (memberExpression == nullptr)
				{
					throw gcnew ArgumentException("This type of expression not supported.", "expression");
				}

				MemberInfo ^memberInfo = memberExpression->Member;
				Debug::Assert(memberInfo != nullptr);

				// Replace an entry if the specified member has already been mapped one way or another.
				SerializeAttribute ^attribute = memberInfo->GetCustomAttributes(SerializeAttribute::typeid, true)->Cast<SerializeAttribute^>().FirstOrDefault();
				if (attribute != nullptr)
				{
//C# TO C++ CONVERTER TODO TASK: Lambda expressions and anonymous methods are not converted by C# to C++ Converter if local variables of the outer method are referenced within the anonymous method:
					Members->RemoveAll((m) =>
					{
						m::Member->Equals(memberInfo);
					});
				}

				SerializationMapEntry ^result = gcnew SerializationMapEntry(memberInfo, gcnew SerializeAttribute(name));
				Members->Add(result);
				return result;
			}
		};
	}
}
