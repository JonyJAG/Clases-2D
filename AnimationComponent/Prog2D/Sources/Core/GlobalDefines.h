#pragma once

#include <string>
#include <vector>
#include <iomanip>
#include <sstream>

#include "External/pugixml.hpp"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

namespace GlobalUtils
{
	inline void Split(std::string _sString, const std::string& _sDelimiter, std::vector<std::string>& tOut_)
	{
		size_t uPos = 0u;
		std::string sToken;

		while ((uPos = _sString.find(_sDelimiter)) != std::string::npos)
		{
			sToken = _sString.substr(0, uPos);
			tOut_.emplace_back(sToken);

			_sString.erase(0, uPos + _sDelimiter.length());
		}

		tOut_.emplace_back(_sString);
	}
}

#define _DESERIALIZE_AS_BASE_TYPE(VarType, defaultValue) \
std::string sXPathString = _sVarName; \
sXPathString.append("|@"); \
sXPathString.append(_sVarName); \
 \
pugi::xpath_node oNode = _oRootNode.node().select_node(sXPathString.c_str()); \
pugi::xml_attribute oAtt; \
if (oNode.attribute()) \
{ \
	oAtt = oNode.attribute(); \
} \
else if (oNode.node()) \
{ \
	oAtt = oNode.node().attribute("Value"); \
} \
 \
if (oAtt) \
{ \
	_rVar_ = oAtt.as_##VarType(defaultValue); \
}

template<class T>
void DeserializeAs(T& _rVar_, const std::string& _sVarName, pugi::xpath_node& _oRootNode)
{
	if (_oRootNode.node())
	{
		std::string sXPathString = "descendant-or-self::";
		sXPathString.append(_sVarName);

		pugi::xpath_node oVarNode = _oRootNode.node().select_node(sXPathString.c_str());
		if (oVarNode.node())
		{
			_rVar_.Deserialize(oVarNode);
		}
	}
}

template<>
inline void DeserializeAs<bool>(bool& _rVar_, const std::string& _sVarName, pugi::xpath_node& _oRootNode)
{
	if (_oRootNode.node())
	{
		_DESERIALIZE_AS_BASE_TYPE(bool, false);
	}
}

template<>
inline void DeserializeAs<int>(int& _rVar_, const std::string& _sVarName, pugi::xpath_node& _oRootNode)
{
	if (_oRootNode.node())
	{
		_DESERIALIZE_AS_BASE_TYPE(int, 0);
	}
}

template<>
inline void DeserializeAs<float>(float& _rVar_, const std::string& _sVarName, pugi::xpath_node& _oRootNode)
{
	if (_oRootNode.node())
	{
		_DESERIALIZE_AS_BASE_TYPE(float, 0.f);
	}
}

template<>
inline void DeserializeAs<double>(double& _rVar_, const std::string& _sVarName, pugi::xpath_node& _oRootNode)
{
	if (_oRootNode.node())
	{
		_DESERIALIZE_AS_BASE_TYPE(double, 0.);
	}
}

template<>
inline void DeserializeAs<unsigned int>(unsigned int& _rVar_, const std::string& _sVarName, pugi::xpath_node& _oRootNode)
{
	if (_oRootNode.node())
	{
		_DESERIALIZE_AS_BASE_TYPE(uint, 0u);
	}
}

template<>
inline void DeserializeAs<std::string>(std::string& _rVar_, const std::string& _sVarName, pugi::xpath_node& _oRootNode)
{
	if (_oRootNode.node())
	{
		_DESERIALIZE_AS_BASE_TYPE(string, "");
	}
}

template<>
inline void DeserializeAs<glm::vec2>(glm::vec2& _rVar_, const std::string& _sVarName, pugi::xpath_node& _oRootNode)
{
	if (_oRootNode.node())
	{
		std::string sVec2;
		DeserializeAs<std::string>(sVec2, _sVarName, _oRootNode);
		std::vector<std::string> tVecValues;
		GlobalUtils::Split(sVec2, ",", tVecValues);
		if (tVecValues.size() == 2u)
		{
			_rVar_.x = std::stof(tVecValues[0u]);
			_rVar_.y = std::stof(tVecValues[1u]);
		}
	}
}

template<>
inline void DeserializeAs<glm::vec3>(glm::vec3& _rVar_, const std::string& _sVarName, pugi::xpath_node& _oRootNode)
{
	if (_oRootNode.node())
	{
		std::string sVec3;
		DeserializeAs<std::string>(sVec3, _sVarName, _oRootNode);
		std::vector<std::string> tVecValues;
		GlobalUtils::Split(sVec3, ",", tVecValues);
		if (tVecValues.size() == 3u)
		{
			_rVar_.x = std::stof(tVecValues[0u]);
			_rVar_.y = std::stof(tVecValues[1u]);
			_rVar_.z = std::stof(tVecValues[2u]);
		}
	}
}

template<>
inline void DeserializeAs<glm::vec4>(glm::vec4& _rVar_, const std::string& _sVarName, pugi::xpath_node& _oRootNode)
{
	if (_oRootNode.node())
	{
		std::string sVec4;
		DeserializeAs<std::string>(sVec4, _sVarName, _oRootNode);
		std::vector<std::string> tVecValues;
		GlobalUtils::Split(sVec4, ",", tVecValues);
		if (tVecValues.size() == 4u)
		{
			_rVar_.x = std::stof(tVecValues[0u]);
			_rVar_.y = std::stof(tVecValues[1u]);
			_rVar_.z = std::stof(tVecValues[2u]);
			_rVar_.w = std::stof(tVecValues[3u]);
		}
	}
}

#define DECLARE_VAR(VarType, VarName) VarType m_##VarName;

#define DESERIALIZE_VAR(VarType, VarName) DeserializeAs(m_##VarName, #VarName, _oRootNode);

#define EMPTY_MACRO(CALL_)

#define BASE_CLASS(myclass) \
public: \
virtual void Deserialize(pugi::xpath_node& _oRootNode); \
private:


#define DERIVED_CLASS(myclass, base) \
typedef base Super; \
public: \
virtual void Deserialize(pugi::xpath_node& _oRootNode) override; \
private:

#define BASE_CLASS_IMPLEMENT(myclass, VariablesXMacro) \
void myclass::Deserialize(pugi::xpath_node& _oRootNode) \
{ \
VariablesXMacro(DESERIALIZE_VAR) \
}

#define DERIVED_CLASS_IMPLEMENT(myclass, VariablesXMacro) \
void myclass::Deserialize(pugi::xpath_node& _oRootNode) \
{ \
Super::Deserialize(_oRootNode); \
VariablesXMacro(DESERIALIZE_VAR) \
}
