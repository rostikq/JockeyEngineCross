//
// Created by rostikq on 6/5/2026.
//

#ifndef JOCKEYENGINECROSS_JENGINEDLL_H
#define JOCKEYENGINECROSS_JENGINEDLL_H


#ifdef JE_EXPORTS
#define JE_API __declspec(dllexport)
#else
#define JE_API __declspec(dllimport)
#endif


#endif //JOCKEYENGINECROSS_JENGINEDLL_H