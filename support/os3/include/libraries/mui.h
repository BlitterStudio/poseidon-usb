/* SPDX-License-Identifier: APL-1.1 */
#ifndef POSEIDON_OS3_LIBRARIES_MUI_H
#define POSEIDON_OS3_LIBRARIES_MUI_H

#include_next <libraries/mui.h>

#if defined(POSEIDON_OS3_CLASS_STARTUP)

Object *__stdargs POSEIDON_OS3_MUI_NewObject(struct Library *mui_base,
                                             CONST_STRPTR classname,
                                             Tag tag1, ...);
Object *__stdargs POSEIDON_OS3_MUI_MakeObject(struct Library *mui_base,
                                              LONG type,
                                              ULONG param1, ...);
LONG __stdargs POSEIDON_OS3_MUI_Request(struct Library *mui_base,
                                        Object *app,
                                        Object *win,
                                        ULONG flags,
                                        CONST_STRPTR title,
                                        CONST_STRPTR gadgets,
                                        CONST_STRPTR format, ...);

#undef MenustripObject
#define MenustripObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Menustrip
#undef MenuObject
#define MenuObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Menu
#undef MenuObjectT
#define MenuObjectT(name) POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Menu, MUIA_Menu_Title, name
#undef PopmenuObject
#define PopmenuObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Popmenu
#undef MenuitemObject
#define MenuitemObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Menuitem
#undef WindowObject
#define WindowObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Window
#undef DtpicObject
#define DtpicObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Dtpic
#undef ImageObject
#define ImageObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Image
#undef BitmapObject
#define BitmapObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Bitmap
#undef BodychunkObject
#define BodychunkObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Bodychunk
#undef PixmapObject
#define PixmapObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Pixmap
#undef NotifyObject
#define NotifyObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Notify
#undef ApplicationObject
#define ApplicationObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Application
#undef TextObject
#define TextObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Text
#undef RectangleObject
#define RectangleObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Rectangle
#undef BalanceObject
#define BalanceObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Balance
#undef ListObject
#define ListObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_List
#undef PropObject
#define PropObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Prop
#undef StringObject
#define StringObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_String
#undef ScrollbarObject
#define ScrollbarObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Scrollbar
#undef ListviewObject
#define ListviewObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Listview
#undef RadioObject
#define RadioObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Radio
#undef VolumelistObject
#define VolumelistObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Volumelist
#undef FloattextObject
#define FloattextObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Floattext
#undef DirlistObject
#define DirlistObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Dirlist
#undef CycleObject
#define CycleObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Cycle
#undef GaugeObject
#define GaugeObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Gauge
#undef ScaleObject
#define ScaleObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Scale
#undef NumericObject
#define NumericObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Numeric
#undef SliderObject
#define SliderObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Slider
#undef NumericbuttonObject
#define NumericbuttonObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Numericbutton
#undef KnobObject
#define KnobObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Knob
#undef LevelmeterObject
#define LevelmeterObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Levelmeter
#undef BoopsiObject
#define BoopsiObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Boopsi
#undef ColorfieldObject
#define ColorfieldObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Colorfield
#undef PenadjustObject
#define PenadjustObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Penadjust
#undef ColoradjustObject
#define ColoradjustObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Coloradjust
#undef PaletteObject
#define PaletteObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Palette
#undef GroupObject
#define GroupObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Group
#undef RegisterObject
#define RegisterObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Register
#undef VirtgroupObject
#define VirtgroupObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Virtgroup
#undef ScrollgroupObject
#define ScrollgroupObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Scrollgroup
#undef PopstringObject
#define PopstringObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Popstring
#undef PopobjectObject
#define PopobjectObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Popobject
#undef PoplistObject
#define PoplistObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Poplist
#undef PopaslObject
#define PopaslObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Popasl
#undef PendisplayObject
#define PendisplayObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Pendisplay
#undef PoppenObject
#define PoppenObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Poppen
#undef AboutmuiObject
#define AboutmuiObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Aboutmui
#undef DataspaceObject
#define DataspaceObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Dataspace
#undef DatamapObject
#define DatamapObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Datamap
#undef ObjectmapObject
#define ObjectmapObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Objectmap
#undef TextdataObject
#define TextdataObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Textdata
#undef VGroup
#define VGroup POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Group
#undef HGroup
#define HGroup POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Group, MUIA_Group_Horiz, TRUE
#undef ColGroup
#define ColGroup(cols) POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Group, MUIA_Group_Columns, (cols)
#undef RowGroup
#define RowGroup(rows) POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Group, MUIA_Group_Rows, (rows)
#undef PageGroup
#define PageGroup POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Group, MUIA_Group_PageMode, TRUE
#undef VGroupV
#define VGroupV POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Virtgroup
#undef HGroupV
#define HGroupV POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Virtgroup, MUIA_Group_Horiz, TRUE
#undef ColGroupV
#define ColGroupV(cols) POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Virtgroup, MUIA_Group_Columns, (cols)
#undef RowGroupV
#define RowGroupV(rows) POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Virtgroup, MUIA_Group_Rows, (rows)
#undef PageGroupV
#define PageGroupV POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Virtgroup, MUIA_Group_PageMode, TRUE
#undef RegisterGroup
#define RegisterGroup(t) POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Register, MUIA_Register_Titles, (t)
#undef TitleObject
#define TitleObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Title
#undef TextinputObject
#define TextinputObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Textinput
#undef TextinputscrollObject
#define TextinputscrollObject POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Textinputscroll

#undef HVSpace
#define HVSpace POSEIDON_OS3_MUI_NewObject(MUIMasterBase, MUIC_Rectangle, TAG_DONE)

#endif

#endif
