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


#define EXPAND(X) X

#define N_VA_ARGS_(_50,_49,_48,_47,_46,_45,_44,_43,_42,_41,_40,_39,_38,_37,_36,_35,_34,_33,_32,_31,_30,_29,_28,_27,_26,_25,_24,_23,_22,_21,_20,_19,_18,_17,_16,_15,_14,_13,_12,_11,_10,_9,_8,_7,_6,_5,_4,_3,_2,_1, N, ...) N
#define N_VA_ARGS(...) N_VA_ARGS_(__VA_ARGS__ __VA_OPT__(,)50,49,48,47,46,45,44,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,24,23,22,21,20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1,0)

#define FE_0(ACTION, ...) 
#define FE_1(ACTION, E1, ...) ACTION(E1)
#define FE_2(ACTION, E2, ...) ACTION(E2) FE_1(ACTION, __VA_ARGS__)
#define FE_3(ACTION, E3, ...) ACTION(E3) FE_2(ACTION, __VA_ARGS__)
#define FE_4(ACTION, E4, ...) ACTION(E4) FE_3(ACTION, __VA_ARGS__)
#define FE_5(ACTION, E5, ...) ACTION(E5) FE_4(ACTION, __VA_ARGS__)
#define FE_6(ACTION, E6, ...) ACTION(E6) FE_5(ACTION, __VA_ARGS__)
#define FE_7(ACTION, E7, ...) ACTION(E7) FE_6(ACTION, __VA_ARGS__)
#define FE_8(ACTION, E8, ...) ACTION(E8) FE_7(ACTION, __VA_ARGS__)
#define FE_9(ACTION, E9, ...) ACTION(E9) FE_8(ACTION, __VA_ARGS__)
#define FE_10(ACTION, E10, ...) ACTION(E10) FE_9(ACTION, __VA_ARGS__)
#define FE_11(ACTION, E11, ...) ACTION(E11) FE_10(ACTION, __VA_ARGS__)
#define FE_12(ACTION, E12, ...) ACTION(E12) FE_11(ACTION, __VA_ARGS__)
#define FE_13(ACTION, E13, ...) ACTION(E13) FE_12(ACTION, __VA_ARGS__)
#define FE_14(ACTION, E14, ...) ACTION(E14) FE_13(ACTION, __VA_ARGS__)
#define FE_15(ACTION, E15, ...) ACTION(E15) FE_14(ACTION, __VA_ARGS__)
#define FE_16(ACTION, E16, ...) ACTION(E16) FE_15(ACTION, __VA_ARGS__)
#define FE_17(ACTION, E17, ...) ACTION(E17) FE_16(ACTION, __VA_ARGS__)
#define FE_18(ACTION, E18, ...) ACTION(E18) FE_17(ACTION, __VA_ARGS__)
#define FE_19(ACTION, E19, ...) ACTION(E19) FE_18(ACTION, __VA_ARGS__)
#define FE_20(ACTION, E20, ...) ACTION(E20) FE_19(ACTION, __VA_ARGS__)
#define FE_21(ACTION, E21, ...) ACTION(E21) FE_20(ACTION, __VA_ARGS__)
#define FE_22(ACTION, E22, ...) ACTION(E22) FE_21(ACTION, __VA_ARGS__)
#define FE_23(ACTION, E23, ...) ACTION(E23) FE_22(ACTION, __VA_ARGS__)
#define FE_24(ACTION, E24, ...) ACTION(E24) FE_23(ACTION, __VA_ARGS__)
#define FE_25(ACTION, E25, ...) ACTION(E25) FE_24(ACTION, __VA_ARGS__)
#define FE_26(ACTION, E26, ...) ACTION(E26) FE_25(ACTION, __VA_ARGS__)
#define FE_27(ACTION, E27, ...) ACTION(E27) FE_26(ACTION, __VA_ARGS__)
#define FE_28(ACTION, E28, ...) ACTION(E28) FE_27(ACTION, __VA_ARGS__)
#define FE_29(ACTION, E29, ...) ACTION(E29) FE_28(ACTION, __VA_ARGS__)
#define FE_30(ACTION, E30, ...) ACTION(E30) FE_29(ACTION, __VA_ARGS__)
#define FE_31(ACTION, E31, ...) ACTION(E31) FE_30(ACTION, __VA_ARGS__)
#define FE_32(ACTION, E32, ...) ACTION(E32) FE_31(ACTION, __VA_ARGS__)
#define FE_33(ACTION, E33, ...) ACTION(E33) FE_32(ACTION, __VA_ARGS__)
#define FE_34(ACTION, E34, ...) ACTION(E34) FE_33(ACTION, __VA_ARGS__)
#define FE_35(ACTION, E35, ...) ACTION(E35) FE_34(ACTION, __VA_ARGS__)
#define FE_36(ACTION, E36, ...) ACTION(E36) FE_35(ACTION, __VA_ARGS__)
#define FE_37(ACTION, E37, ...) ACTION(E37) FE_36(ACTION, __VA_ARGS__)
#define FE_38(ACTION, E38, ...) ACTION(E38) FE_37(ACTION, __VA_ARGS__)
#define FE_39(ACTION, E39, ...) ACTION(E39) FE_38(ACTION, __VA_ARGS__)
#define FE_40(ACTION, E40, ...) ACTION(E40) FE_39(ACTION, __VA_ARGS__)
#define FE_41(ACTION, E41, ...) ACTION(E41) FE_40(ACTION, __VA_ARGS__)
#define FE_42(ACTION, E42, ...) ACTION(E42) FE_41(ACTION, __VA_ARGS__)
#define FE_43(ACTION, E43, ...) ACTION(E43) FE_42(ACTION, __VA_ARGS__)
#define FE_44(ACTION, E44, ...) ACTION(E44) FE_43(ACTION, __VA_ARGS__)
#define FE_45(ACTION, E45, ...) ACTION(E45) FE_44(ACTION, __VA_ARGS__)
#define FE_46(ACTION, E46, ...) ACTION(E46) FE_45(ACTION, __VA_ARGS__)
#define FE_47(ACTION, E47, ...) ACTION(E47) FE_46(ACTION, __VA_ARGS__)
#define FE_48(ACTION, E48, ...) ACTION(E48) FE_47(ACTION, __VA_ARGS__)
#define FE_49(ACTION, E49, ...) ACTION(E49) FE_48(ACTION, __VA_ARGS__)
#define FE_50(ACTION, E50, ...) ACTION(E50) FE_49(ACTION, __VA_ARGS__)


#define FOREACH__(FN, NARGS, ...) FE_##NARGS(FN, __VA_ARGS__) 
#define FOREACH_(FN, NARGS, ...) FOREACH__(FN, NARGS, __VA_ARGS__)
#define FOREACH(FN, ...) FOREACH_(FN, N_VA_ARGS(__VA_ARGS__), __VA_ARGS__)


#define FE2_0(ACTION, ...) 
#define FE2_2(ACTION, E1, E2, ...) ACTION(E1, E2) FE2_0(ACTION, __VA_ARGS__)
#define FE2_4(ACTION, E3, E4, ...) ACTION(E3, E4) FE2_2(ACTION, __VA_ARGS__)
#define FE2_6(ACTION, E5, E6, ...) ACTION(E5, E6) FE2_4(ACTION, __VA_ARGS__)
#define FE2_8(ACTION, E7, E8, ...) ACTION(E7, E8) FE2_6(ACTION, __VA_ARGS__)
#define FE2_10(ACTION, E9, E10, ...) ACTION(E9, E10) FE2_8(ACTION, __VA_ARGS__)
#define FE2_12(ACTION, E11, E12, ...) ACTION(E11,E12) FE2_10(ACTION, __VA_ARGS__)
#define FE2_14(ACTION, E13, E14, ...) ACTION(E13,E14) FE2_12(ACTION, __VA_ARGS__)
#define FE2_16(ACTION, E15, E16, ...) ACTION(E15,E16) FE2_14(ACTION, __VA_ARGS__)
#define FE2_18(ACTION, E17, E18, ...) ACTION(E17,E18) FE2_16(ACTION, __VA_ARGS__)
#define FE2_20(ACTION, E19, E20, ...) ACTION(E19,E20) FE2_18(ACTION, __VA_ARGS__)
#define FE2_22(ACTION, E21, E22, ...) ACTION(E21,E22) FE2_20(ACTION, __VA_ARGS__)
#define FE2_24(ACTION, E23, E24, ...) ACTION(E23,E24) FE2_22(ACTION, __VA_ARGS__)
#define FE2_26(ACTION, E25, E26, ...) ACTION(E25,E26) FE2_24(ACTION, __VA_ARGS__)
#define FE2_28(ACTION, E27, E28, ...) ACTION(E27,E28) FE2_26(ACTION, __VA_ARGS__)
#define FE2_30(ACTION, E29, E30, ...) ACTION(E29,E30) FE2_28(ACTION, __VA_ARGS__)
#define FE2_32(ACTION, E31, E32, ...) ACTION(E31,E32) FE2_30(ACTION, __VA_ARGS__)
#define FE2_34(ACTION, E33, E34, ...) ACTION(E33,E34) FE2_32(ACTION, __VA_ARGS__)
#define FE2_36(ACTION, E35, E36, ...) ACTION(E35,E36) FE2_34(ACTION, __VA_ARGS__)
#define FE2_38(ACTION, E37, E38, ...) ACTION(E37,E38) FE2_36(ACTION, __VA_ARGS__)
#define FE2_40(ACTION, E39, E40, ...) ACTION(E39,E40) FE2_38(ACTION, __VA_ARGS__)
#define FE2_42(ACTION, E41, E42, ...) ACTION(E41,E42) FE2_40(ACTION, __VA_ARGS__)
#define FE2_44(ACTION, E43, E44, ...) ACTION(E43,E44) FE2_42(ACTION, __VA_ARGS__)
#define FE2_46(ACTION, E45, E46, ...) ACTION(E45,E46) FE2_44(ACTION, __VA_ARGS__)
#define FE2_48(ACTION, E47, E48, ...) ACTION(E47,E48) FE2_46(ACTION, __VA_ARGS__)
#define FE2_50(ACTION, E49, E50, ...) ACTION(E49,E50) FE2_48(ACTION, __VA_ARGS__)

#define FOREACH2__(FN, NARGS, ...) FE2_##NARGS(FN, __VA_ARGS__) 
#define FOREACH2_(FN, NARGS, ...) FOREACH2__(FN, NARGS, __VA_ARGS__)
#define FOREACH2(FN, ...) FOREACH2_(FN, N_VA_ARGS(__VA_ARGS__), __VA_ARGS__)



#define _DESERIALIZE_AS_BASE_TYPE(VarType, defaultValue) \
std::string sXPathString = "descendant-or-self::"; \
sXPathString.append(_sVarName); \
sXPathString.append("|descendant-or-self::*[@"); \
sXPathString.append(_sVarName); \
sXPathString.append("]"); \
 \
pugi::xpath_node oNode = _oRootNode.select_node(sXPathString.c_str()); \
pugi::xml_attribute oAtt; \
if (oNode.node()) \
{ \
	oAtt = oNode.node().attribute("Value"); \
	if (!oAtt) \
	{ \
		oAtt = oNode.node().attribute(_sVarName.c_str()); \
	} \
} \
 \
if (oAtt) \
{ \
	_rVar_ = oAtt.as_##VarType(defaultValue); \
}\
else\
{\
	_rVar_ = defaultValue; \
}

template<class T>
void DeserializeAs(T& _rVar_, const std::string& _sVarName, pugi::xml_node& _oRootNode)
{
	if (_oRootNode)
	{
		std::string sXPathString = "descendant-or-self::";
		sXPathString.append(_sVarName);

		pugi::xpath_node oVarNode = _oRootNode.select_node(sXPathString.c_str());
		if (oVarNode.node())
		{
			_rVar_.Deserialize(oVarNode.node());
		}
	}
}
//"descendant-or-self::sVar"
//"sVar|@sVar"
template<>
inline void DeserializeAs<bool>(bool& _rVar_, const std::string& _sVarName, pugi::xml_node& _oRootNode)
{
	if (_oRootNode)
	{
		_DESERIALIZE_AS_BASE_TYPE(bool, false);
	}
}

template<>
inline void DeserializeAs<int>(int& _rVar_, const std::string& _sVarName, pugi::xml_node& _oRootNode)
{
	if (_oRootNode)
	{
		_DESERIALIZE_AS_BASE_TYPE(int, 0);
	}
}

template<>
inline void DeserializeAs<float>(float& _rVar_, const std::string& _sVarName, pugi::xml_node& _oRootNode)
{
	if (_oRootNode)
	{
		_DESERIALIZE_AS_BASE_TYPE(float, 0.f);
	}
}

template<>
inline void DeserializeAs<double>(double& _rVar_, const std::string& _sVarName, pugi::xml_node& _oRootNode)
{
	if (_oRootNode)
	{
		_DESERIALIZE_AS_BASE_TYPE(double, 0.);
	}
}

template<>
inline void DeserializeAs<unsigned int>(unsigned int& _rVar_, const std::string& _sVarName, pugi::xml_node& _oRootNode)
{
	if (_oRootNode)
	{
		_DESERIALIZE_AS_BASE_TYPE(uint, 0u);
	}
}

template<>
inline void DeserializeAs<std::string>(std::string& _rVar_, const std::string& _sVarName, pugi::xml_node& _oRootNode)
{
	if (_oRootNode)
	{
		_DESERIALIZE_AS_BASE_TYPE(string, "");
	}
}

template<>
inline void DeserializeAs<glm::vec2>(glm::vec2& _rVar_, const std::string& _sVarName, pugi::xml_node& _oRootNode)
{
	if (_oRootNode)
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
inline void DeserializeAs<glm::vec3>(glm::vec3& _rVar_, const std::string& _sVarName, pugi::xml_node& _oRootNode)
{
	if (_oRootNode)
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
inline void DeserializeAs<glm::vec4>(glm::vec4& _rVar_, const std::string& _sVarName, pugi::xml_node& _oRootNode)
{
	if (_oRootNode)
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

#define DECLARE_VECTOR(VectorType, VarName) std::vector<VectorType*> m_##VarName;

#define DESERIALIZE_VAR(VarType, VarName) DeserializeAs(m_##VarName, #VarName, _oRootNode);
#define DESERIALIZE_VECTOR(VectorType, VarName) \
if (_oRootNode) \
{\
	std::string sXPathString = "descendant-or-self::"; \
	sXPathString.append(#VarName); \
\
	pugi::xpath_node oVarNode = _oRootNode.select_node(sXPathString.c_str());\
	if (oVarNode.node()) \
	{\
		for(pugi::xml_node oNode = oVarNode.node().first_child();oNode; oNode = oNode.next_sibling())\
		{\
			VectorType* pNewItem = new VectorType();\
			if(pNewItem)\
			{\
				pNewItem->Deserialize(oNode);\
				m_##VarName.emplace_back(pNewItem);\
			}\
		}\
	}\
}

#define EMPTY_MACRO(CALL_)

#define BASE_CLASS(myclass) \
public: \
virtual void Deserialize(pugi::xml_node& _oRootNode); \
private:

#define DERIVED_CLASS(myclass, base) \
typedef base Super; \
public: \
virtual void Deserialize(pugi::xml_node& _oRootNode) override; \
private:

#define BASE_CLASS_IMPLEMENT(myclass, VariablesXMacro, VectorsXMacro) \
void myclass::Deserialize(pugi::xml_node& _oRootNode) \
{ \
VariablesXMacro(DESERIALIZE_VAR) \
VectorsXMacro(DESERIALIZE_VECTOR) \
}

#define DERIVED_CLASS_IMPLEMENT(myclass, VariablesXMacro, VectorsXMacro) \
void myclass::Deserialize(pugi::xml_node& _oRootNode) \
{ \
Super::Deserialize(_oRootNode); \
VariablesXMacro(DESERIALIZE_VAR) \
VectorsXMacro(DESERIALIZE_VECTOR) \
}


// ENUM
#define DECLARE_ENUM_VALUE(_ENUM) _ENUM, 
#define DECLARE_ENUM(_NAME, ...) \
struct _NAME \
{ \
	enum Enum\
	{ \
		Invalid = -1, \
		FOREACH(DECLARE_ENUM_VALUE, __VA_ARGS__) \
		Count \
	}; \
_NAME() : eValue(Invalid) {};\
_NAME(Enum _eValue) : eValue(_eValue) {};\
 \
	static Enum ToEnum(const char* _sEnum) \
	{ \
		FOREACH(STRING_TO_ENUM, __VA_ARGS__) \
		return Enum::Invalid; \
	}; \
 \
	static const char* ToStr(Enum _eValue) \
	{ \
		FOREACH(ENUM_TO_STRING, __VA_ARGS__) \
		return "Invalid"; \
	}; \
	void operator=(const _NAME& _rh) \
	{ \
		eValue = _rh.eValue;\
	}\
	void operator=(const Enum& _rh) \
	{ \
		eValue = _rh;\
	}\
	operator Enum() const\
	{\
		return eValue;\
	}\
void Deserialize(pugi::xml_node _oRootNode)\
{\
std::string sValue = "";\
DeserializeAs(sValue, "Value", _oRootNode);\
eValue = ToEnum(sValue.c_str());\
};\
	Enum eValue = Invalid;\
};

#define STRING_TO_ENUM(_STR) \
if(strcmp(#_STR, _sEnum) == 0) \
{ \
	return Enum::_STR; \
}

#define ENUM_TO_STRING(_ENUM) \
if(_eValue == Enum::_ENUM) \
{ \
	return #_ENUM; \
}

// END ENUM