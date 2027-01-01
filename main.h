/**
 * @file        main.h
 * @brief       Модуль точки входа в программу uDayDock (заголовочный файл).
 * @details     Содержит имя и константы версии модуля main. История изменений
 *              модуля ведётся в этом файле; main.cpp хранит только текущие
 *              @date и @version.
 *
 * @author      Артур Маркарян
 * @date        01.01.2027
 * @version     0.1.1.2
 * @license		LGPLv3
 * @copyright   Arthur Markaryan
 *
 * @par Changelog:
 * 01.01.2027   v0.1.1.2    Arthur Markaryan - license: switch the project license to LGPLv3;
 *                          docs: update license files and README, synchronize application version metadata.
 * 01.01.2027   v0.1.1.1    Arthur Markaryan - docs: move changelog from main.cpp, add module version constants and Doxygen comments;
 *                          fix: describe actual startup behavior; style: convert indentation to tabs;
 *                          build: require Qt 6.9 and synchronize application version metadata.
 * 30.12.2026   v0.1.1.0    Arthur Markaryan - style: add Doxygen file header.
 * 30.12.2026   v0.1.0.0    Arthur Markaryan - feat: Initial implementation.
 *
 * @see         main.cpp, uDayDockWindow
 */

#ifndef _MAIN_H_
#define _MAIN_H_

/* Module version ------------------------------------------------------------*/

//! main module version number (версия модуля точки входа).
#define MAIN_NAME				"main"
#define MAIN_VERSION_MAIN		(0x00U)	/*!< [31:24] main version */
#define MAIN_VERSION_SUB1		(0x01U)	/*!< [23:16] sub1 version */
#define MAIN_VERSION_SUB2		(0x01U)	/*!< [15:8]  sub2 version */
#define MAIN_VERSION_RC			(0x02U)	/*!< [7:0]   release candidate */
#define MAIN_VERSION			((MAIN_VERSION_MAIN << 24) \
								|(MAIN_VERSION_SUB1 << 16) \
								|(MAIN_VERSION_SUB2 << 8 ) \
								|(MAIN_VERSION_RC))

#endif // _MAIN_H_
