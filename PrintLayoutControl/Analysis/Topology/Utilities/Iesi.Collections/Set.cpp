#include "Set.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Specialized;
using namespace System::Reflection;
namespace Iesi
{
	namespace Collections
	{

		ISet ^Set::Union(ISet ^a)
		{
			ISet ^resultSet = safe_cast<ISet^>(this->Clone());
			if (a != nullptr)
			{
				resultSet->AddAll(a);
			}
			return resultSet;
		}

		ISet ^Set::Union(ISet ^a, ISet ^b)
		{
			if (a == nullptr && b == nullptr)
			{
				return nullptr;
			}
			else if (a == nullptr)
			{
				return safe_cast<ISet^>(b->Clone());
			}
			else if (b == nullptr)
			{
				return safe_cast<ISet^>(a->Clone());
			}
			else
			{
				return a->Union(b);
			}
		}

		Set ^Set::operator | (Set ^a, Set ^b)
		{
			return safe_cast<Set^>(Union(a, b));
		}

		ISet ^Set::Intersect(ISet ^a)
		{
			ISet ^resultSet = safe_cast<ISet^>(this->Clone());
			if (a != nullptr)
			{
				resultSet->RetainAll(a);
			}
			else
			{
				resultSet->Clear();
			}
			return resultSet;
		}

		ISet ^Set::Intersect(ISet ^a, ISet ^b)
		{
			if (a == nullptr && b == nullptr)
			{
				return nullptr;
			}
			else if (a == nullptr)
			{
				return b->Intersect(a);
			}
			else
			{
				return a->Intersect(b);
			}
		}

		Set ^Set::operator & (Set ^a, Set ^b)
		{
			return safe_cast<Set^>(Intersect(a, b));
		}

		ISet ^Set::Minus(ISet ^a)
		{
			ISet ^resultSet = safe_cast<ISet^>(this->Clone());
			if (a != nullptr)
			{
				resultSet->RemoveAll(a);
			}
			return resultSet;
		}

		ISet ^Set::Minus(ISet ^a, ISet ^b)
		{
			if (a == nullptr)
			{
				return nullptr;
			}
			else
			{
				return a->Minus(b);
			}
		}

		Set ^Set::operator - (Set ^a, Set ^b)
		{
			return safe_cast<Set^>(Minus(a, b));
		}

		ISet ^Set::ExclusiveOr(ISet ^a)
		{
			ISet ^resultSet = safe_cast<ISet^>(this->Clone());
			for each (Object ^element in a)
			{
				if (resultSet->Contains(element))
				{
					resultSet->Remove(element);
				}
				else
				{
					resultSet->Add(element);
				}
			}
			return resultSet;
		}

		ISet ^Set::ExclusiveOr(ISet ^a, ISet ^b)
		{
			if (a == nullptr && b == nullptr)
			{
				return nullptr;
			}
			else if (a == nullptr)
			{
				return safe_cast<ISet^>(b->Clone());
			}
			else if (b == nullptr)
			{
				return safe_cast<ISet^>(a->Clone());
			}
			else
			{
				return a->ExclusiveOr(b);
			}
		}

		Set ^Set::operator ^(Set ^a, Set ^b)
		{
			return safe_cast<Set^>(ExclusiveOr(a, b));
		}

		Object ^Set::Clone()
		{
			Set ^newSet = safe_cast<Set^>(Activator::CreateInstance(this->GetType()));
			newSet->AddAll(this);
			return newSet;
		}
	}
}
