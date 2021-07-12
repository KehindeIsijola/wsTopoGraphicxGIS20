#include "SerializationMapEntry.h"
#include "SerializeAttribute.h"

using namespace System;
using namespace System::Reflection;
namespace TopoGraphicxGIS
{
	namespace Serialization
	{

		SerializationMapEntry::SerializationMapEntry(MemberInfo ^memberInfo, SerializeAttribute ^attribute)
		{
			Member = memberInfo;
			Attribute = attribute;
		}

		SerializationMapEntry ^SerializationMapEntry::AsConstructorArgument(int index)
		{
			Attribute->ConstructorArgumentIndex = index;
			return this;
		}

		SerializationMapEntry ^SerializationMapEntry::WithFormatterType(Type ^formatterType)
		{
			Attribute->Formatter = formatterType;
			return this;
		}

		bool SerializationMapEntry::Equals(Object ^obj)
		{
			auto other = dynamic_cast<SerializationMapEntry^>(obj);
			if (other == nullptr)
			{
				return false;
			}

			return other->Member == Member && other->Attribute == Attribute;
		}

		int SerializationMapEntry::GetHashCode()
		{
			return Member->GetHashCode() ^ Attribute->GetHashCode();
		}
	}
}
