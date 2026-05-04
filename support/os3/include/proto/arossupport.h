/* SPDX-License-Identifier: APL-1.1 */
#ifndef POSEIDON_OS3_PROTO_AROSSUPPORT_H
#define POSEIDON_OS3_PROTO_AROSSUPPORT_H

#include <exec/types.h>
#include <utility/tagitem.h>

static inline struct TagItem *LibNextTagItem(struct TagItem **tag_list_ptr)
{
    struct TagItem *tag;

    if(!tag_list_ptr)
    {
        return NULL;
    }

    tag = *tag_list_ptr;
    while(tag)
    {
        switch(tag->ti_Tag)
        {
            case TAG_DONE:
                *tag_list_ptr = NULL;
                return NULL;

            case TAG_IGNORE:
                tag++;
                break;

            case TAG_MORE:
                tag = (struct TagItem *)tag->ti_Data;
                break;

            case TAG_SKIP:
                tag += tag->ti_Data + 1;
                break;

            default:
                *tag_list_ptr = tag + 1;
                return tag;
        }
    }

    *tag_list_ptr = NULL;
    return NULL;
}

static inline struct TagItem *LibFindTagItem(Tag tag_value,
                                             const struct TagItem *tag_list)
{
    struct TagItem *cursor = (struct TagItem *)tag_list;
    struct TagItem *tag;

    while((tag = LibNextTagItem(&cursor)) != NULL)
    {
        if(tag->ti_Tag == tag_value)
        {
            return tag;
        }
    }

    return NULL;
}

static inline IPTR LibGetTagData(Tag tag_value,
                                 IPTR default_value,
                                 const struct TagItem *tag_list)
{
    struct TagItem *tag = LibFindTagItem(tag_value, tag_list);

    return tag ? tag->ti_Data : default_value;
}

#endif /* POSEIDON_OS3_PROTO_AROSSUPPORT_H */
