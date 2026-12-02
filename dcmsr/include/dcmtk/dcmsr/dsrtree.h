/*
 *
 *  Copyright (C) 2000-2026, OFFIS e.V.
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  This software and supporting documentation were developed by
 *
 *    OFFIS e.V.
 *    R&D Division Health
 *    Escherweg 2
 *    D-26121 Oldenburg, Germany
 *
 *
 *  Module: dcmsr
 *
 *  Author: Joerg Riesmeier
 *
 *  Purpose:
 *    classes: DSRTreeNode, DSRTree
 *
 */


#ifndef DSRTREE_H
#define DSRTREE_H

#include "dcmtk/config/osconfig.h"   /* make sure OS specific configuration is included first */

#include "dcmtk/dcmsr/dsrtypes.h"
#include "dcmtk/dcmsr/dsrtncsr.h"

#include "dcmtk/ofstd/ofutil.h"


/*-----------------------*
 *  forward declaration  *
 *-----------------------*/

template <typename T> class DSRTree;


/*---------------------*
 *  class declaration  *
 *---------------------*/

/** Class for tree nodes
 ** @note Derived classes that modify the references to other nodes directly (e.g. when
 *        reading a document) have to keep them consistent, i.e. the last child node and
 *        the number of child nodes have to be updated whenever the list of child nodes
 *        changes, and the parent node has to be set for each new child node.
 */
class DCMTK_DCMSR_EXPORT DSRTreeNode
  : protected DSRTypes
{
    // allow direct access to member variables
    friend class DSRTree<DSRTreeNode>;
    friend class DSRTree<DSRDocumentTreeNode>;

  public:

    /** (default) constructor
     ** @param  annotation  optional annotation that should be set as the initial value
     */
    DSRTreeNode(const DSRTreeNodeAnnotation &annotation = DSRTreeNodeAnnotation())
      : Prev(NULL),
        Next(NULL),
        Down(NULL),
        Up(NULL),
        Last(NULL),
        ChildCount(0),
        Annotation(annotation),
        Ident(createIdent())
    {
    }

    /** destructor
     */
    virtual ~DSRTreeNode()
    {
    }

    /** clone this tree node.
     *  Actually, a new tree node is created since the pointer members are not needed.
     *  Only the optional annotation is copied.
     ** @return copy of this tree node
     */
    virtual DSRTreeNode *clone() const
    {
        return new DSRTreeNode(Annotation);
    }

    /** get pointer to previous tree node
     ** @return pointer to previous tree node (might be NULL)
     */
    inline DSRTreeNode *getPrev() const
    {
        return Prev;
    }

    /** get pointer to next tree node
     ** @return pointer to next tree node (might be NULL)
     */
    inline DSRTreeNode *getNext() const
    {
        return Next;
    }

    /** get pointer to first child node
     ** @return pointer to first child node (might be NULL)
     */
    inline DSRTreeNode *getDown() const
    {
        return Down;
    }

    /** get pointer to parent node.
     *  The nodes on the top level of a tree (i.e. the root node and its siblings) have
     *  no parent node.  Please note that the parent node is always part of the same tree,
     *  i.e. it does not cross the boundary of an included template, which might also be
     *  included by other nodes, e.g. after the tree has been copied.
     ** @return pointer to parent node (might be NULL)
     */
    inline DSRTreeNode *getUp() const
    {
        return Up;
    }

    /** get pointer to last child node
     ** @return pointer to last child node (might be NULL)
     */
    inline DSRTreeNode *getLast() const
    {
        return Last;
    }

    /** get number of child nodes.
     *  Only the direct child nodes of this node are counted, i.e. not their child nodes
     *  (if any).  Nodes of an included template are also not counted, since they are not
     *  part of the same tree.
     ** @return number of child nodes (0 if there are none)
     */
    inline size_t getChildCount() const
    {
        return ChildCount;
    }

    /** get unique identifier of this node
     ** @return unique identifier of this node, 0 if no unique identifier could be created
     */
    inline NodeID getIdent() const
    {
        return Ident;
    }

    /** check whether this node has a valid identifier.
     *  The identifier is invalid (i.e. 0) if no more unique identifiers could be
     *  created when this node was created. Such a node is never added to a tree.
     ** @return OFTrue if the identifier of this node is valid, OFFalse otherwise
     */
    inline OFBool hasValidNodeID() const
    {
        return (Ident > 0);
    }

    /** check whether this node has a (non-empty) annotation
     ** @return OFTrue if this node has a (non-empty) annotation, OFFalse otherwise
     */
    inline OFBool hasAnnotation() const
    {
        return !Annotation.isEmpty();
    }

    /** clear annotation of this node
     */
    inline void clearAnnotation()
    {
        Annotation.clear();
    }

    /** get annotation of this node (optional)
     ** @return annotation of this node (might be empty)
     */
    inline const DSRTreeNodeAnnotation &getAnnotation() const
    {
        return Annotation;
    }

    /** set annotation of this node (optional)
     ** @param  annotation  annotation to be set
     */
    inline void setAnnotation(const DSRTreeNodeAnnotation &annotation)
    {
        Annotation = annotation;
    }


  protected:

    /** get ID of the next node to be created.
     *  Please note that in multi-thread applications, the returned value is not
     *  necessarily the ID of the next node created by the calling thread, since other
     *  threads might create new nodes in the meantime.
     ** @return ID of the next node to be created, 0 if no more IDs can be created (i.e.
     *          the maximum number of nodes has been reached)
     */
    static NodeID getNextNodeID();

    /** set ID of the next node to be created.
     *  @warning This method is intended for testing purposes only, e.g. in order to
     *           check the handling of an overflow of the tree node counter. It should
     *           not be called while other threads are creating new nodes.
     ** @param  nodeID  ID of the next node to be created (has to be greater than 0)
     ** @return OFTrue if the given ID is valid and has been set, OFFalse otherwise
     */
    static OFBool setNextNodeID(const NodeID nodeID);

    /// pointer to previous tree node (if any)
    DSRTreeNode *Prev;
    /// pointer to next tree node (if any)
    DSRTreeNode *Next;
    /// pointer to first child node (if any)
    DSRTreeNode *Down;
    /// pointer to parent node (if any)
    DSRTreeNode *Up;
    /// pointer to last child node (if any), see class description
    DSRTreeNode *Last;
    /// number of child nodes (0 if there are none), see class description
    size_t ChildCount;

    /// annotation of the tree node (optional)
    DSRTreeNodeAnnotation Annotation;


  private:

    /** create a new unique identifier from the global node counter.
     *  This function is thread-safe if DCMTK is compiled with thread support. If the
     *  maximum value of the counter has been reached, an error is reported and the
     *  invalid identifier 0 is returned, i.e. the node cannot be added to a tree.
     ** @return new unique identifier, 0 if no more identifiers can be created
     */
    static NodeID createIdent();

    /// unique identifier (created automatically)
    const NodeID Ident;


 // --- declaration of copy constructor and assignment operator

    DSRTreeNode(const DSRTreeNode &);
    DSRTreeNode &operator=(const DSRTreeNode &);
};


/** Class managing a tree of nodes.
 *  The tree has an internal cursor that points to the current node.  See class
 *  DSRTreeNodeCursor for details on the behavior of this cursor, e.g. in case of an
 *  error.
 */
template<typename T = DSRTreeNode> class DSRTree
  : public DSRTreeNodeCursor<T>,
    protected DSRTypes
{

  public:

    // ensure that NodeID from DSRTypes is used (avoids ambiguity with DSRTreeNodeCursor)
    using DSRTypes::NodeID;

    /** default constructor
     */
    DSRTree();

    /** copy constructor.
     *  Please note that the internal cursor is not copied but reset, i.e. set to the
     *  root node.
     ** @param  tree  tree to be copied
     */
    DSRTree(const DSRTree<T> &tree);

    /** destructor
     */
    virtual ~DSRTree();

    /** assignment operator.
     *  Please note that internally the copy constructor is used, so the same comments
     *  apply.
     ** @param  tree  tree to be copied
     ** @return reference to this tree after copying
     */
    DSRTree &operator=(DSRTree<T> tree);

    /** clear all member variables, i.e.\ the tree with all nodes
     */
    virtual void clear();

    /** clear annotations of all tree nodes
     */
    void clearAnnotations();

    /** check whether tree has any nodes
     ** @return OFTrue if tree is empty, OFFalse otherwise
     */
    inline OFBool isEmpty() const;

    /** count number of nodes in the tree.
     *  This method iterates over all nodes that are stored in the tree.
     ** @return number of nodes, 0 if tree is empty
     */
    size_t countNodes() const;

    /** get ID of the next node to be created.
     *  The node ID uniquely identifies a content item in the document tree. Please note
     *  that in multi-thread applications, the returned value is not necessarily the ID
     *  of the next node created by the calling thread, since other threads might create
     *  new nodes in the meantime.
     ** @return ID of the next node to be created, 0 if no more IDs can be created
     */
    inline NodeID getNextNodeID() const;

    /** set internal cursor to root node
     ** @return ID of root node if successful, 0 otherwise
     */
    inline NodeID gotoRoot();

    /** set internal cursor to specified node.
     *  If the node cannot be found, the cursor might have been moved and might even be
     *  invalid (see DSRTreeNodeCursor).
     ** @param  searchID       ID of the node to set the cursor to
     *  @param  startFromRoot  flag indicating whether to start from the root node
     *                         or the current one
     ** @return ID of the new current node if successful, 0 otherwise
     */
    NodeID gotoNode(const NodeID searchID,
                    const OFBool startFromRoot = OFTrue);

    /** set internal cursor to specified node.
     *  If the node cannot be found, the cursor might have been moved (see
     *  DSRTreeNodeCursor).
     ** @param  reference      position string of the node to set the cursor to.
     *                         (the format is e.g. "1.2.3" for the third child of the
     *                         second child of the first node - see DSRTreeNodeCursor).
     *  @param  startFromRoot  flag indicating whether to start from the root node
     *                         or the current one
     ** @return ID of the new current node if successful, 0 otherwise
     */
    NodeID gotoNode(const OFString &reference,
                    const OFBool startFromRoot = OFTrue);

    /** set internal cursor to specified node.
     *  If the node cannot be found, the cursor might have been moved and might even be
     *  invalid (see DSRTreeNodeCursor).
     ** @param  annotation     annotation of the node to set the cursor to
     *  @param  startFromRoot  flag indicating whether to start from the root node
     *                         or the current one
     ** @return ID of the new current node if successful, 0 otherwise
     */
    NodeID gotoNode(const DSRTreeNodeAnnotation &annotation,
                    const OFBool startFromRoot = OFTrue);

    /** set internal cursor to specified node (given by its value).
     *  This method requires that T implements the comparison operator "not equal".
     *  If the node cannot be found, the cursor might have been moved and might even be
     *  invalid (see DSRTreeNodeCursor).
     ** @param  nodeValue      value of the node to set the cursor to
     *  @param  startFromRoot  flag indicating whether to start from the root node
     *                         or the current one
     ** @return ID of the new current node if successful, 0 otherwise
     */
    NodeID gotoNode(const T &nodeValue,
                    const OFBool startFromRoot = OFTrue);

    /** add new node to the current one.
     *  Please note that no copy of the given node is created.  Therefore, the node
     *  should be created with new() - do not use a reference to a local variable.
     *  If the node could be added successfully, the cursor is set to it automatically.
     *  Otherwise, the cursor remains unchanged.  A node with an invalid ID (i.e. 0) is
     *  never added, and neither is a node if the cursor is invalid (e.g. after a failed
     *  search) but the tree is not empty.  The given node must not be part of another
     *  tree.
     ** @param  node     pointer to the new node to be added
     *  @param  addMode  flag specifying at which position to add the new node
     ** @return ID of the new node if successful, 0 otherwise
     */
    virtual NodeID addNode(T *node,
                           const E_AddMode addMode = AM_afterCurrent);

    /** replace current node by the given one.
     *  Please note that no copy of the given node is created.  Therefore, the node
     *  should be created with new() - do not use a reference to a local variable.  If
     *  the node could be replaced successfully, the "old" node (and all of its child
     *  nodes) are deleted, and the cursor is set to the new one.  Otherwise, the cursor
     *  remains unchanged.  A node with an invalid ID (i.e. 0) is never used as a
     *  replacement.
     ** @param  node  pointer to the new node to replace the current one
     ** @return ID of the new node if successful, 0 otherwise
     */
    virtual NodeID replaceNode(T *node);

    /** extract current node from tree.
     *  Please note that not only the specified node but also all of its child nodes are
     *  extracted from the tree.  Afterwards, the cursor is set to the next sibling (if
     *  any), otherwise to the previous sibling (if any), otherwise to the parent node
     *  (if any).  If the tree is empty, the cursor is invalid.
     ** @return pointer to extracted node, NULL in case of error (or the tree was empty)
     */
    virtual T *extractNode();

    /** get pointer to root node and "forget" the internal reference to this node.
     *  In other words: after calling this method, the stored tree will be empty and the
     *  internal cursor will be invalid.  This also means that the caller is responsible
     *  for deleting the allocated memory.
     ** @return pointer to root node, might be NULL (empty tree)
     */
    virtual T *getAndRemoveRootNode();

    /** remove current node from tree.
     *  Please note that not only the specified node but also all of its child nodes are
     *  removed from the tree and then deleted.  Afterwards, the cursor is set to the next
     *  sibling (if any), otherwise to the previous sibling (if any), otherwise to the
     *  parent node (if any).  If the tree is empty, the cursor is invalid.
     ** @return ID of the node which became the current one after deletion, 0 if an error
     *          occurred or the tree is now empty.
     */
    virtual NodeID removeNode();

    /** extract a subtree, i.e.\ a fragment from this tree.
     *  The subtree is specified by the current node, which becomes the root of the subtree.
     ** @return pointer to the extracted subtree, NULL in case of error
     */
    virtual DSRTree<T> *extractSubTree();

    /** clone a subtree, i.e.\ a fragment of this tree.
     *  The cloning starts with the current node and ends with the given node.
     ** @param  stopAfterNodeID  ID of the node after which the cloning should stop.
     *                           By default (0), the process ends after cloning the
     *                           current node with all of its child nodes (if any).
     ** @return pointer to a copy of the specified subtree, NULL in case of error
     */
    virtual DSRTree<T> *cloneSubTree(const NodeID stopAfterNodeID = 0) const;


  protected:

    /** special constructor that receives a pointer to the root node.
     *  Please note that the 'rootNode' and the associated tree is not copied!
     ** @param  rootNode  pointer to the root node of the "new" tree
     */
    DSRTree(T *rootNode);

    /** special copy constructor that clones a particular subtree only
     ** @param  startCursor      cursor pointing to first node of the subtree to be
     *                           copied
     *  @param  stopAfterNodeID  ID of the node after which the cloning should stop
     */
    DSRTree(const DSRTreeNodeCursor<T> &startCursor,
            NodeID stopAfterNodeID);

    /** fast, non-throwing swap function.
     *  The time complexity of this function is constant.
     ** @param  tree  tree to swap with
     */
    void swap(DSRTree<T> &tree);

    /** get pointer to root node
     ** @return pointer to root node, might be NULL (empty tree)
     */
    virtual T *getRoot() const;

    /** delete a tree given by its root node.
     *  Please note that the given 'rootNode' pointer becomes invalid afterwards.
     ** @param  rootNode  pointer to the root node of the tree to be deleted
     */
    virtual void deleteTreeFromRootNode(T *rootNode);


  private:

    /** set the parent node of the given node and all its following siblings
     ** @param  node    pointer to the first node of a list of siblings (might be NULL)
     *  @param  parent  pointer to the parent node (NULL for the top level of a tree)
     *  @param  count   variable that receives the number of nodes in the list of
     *                  siblings (0 if 'node' is NULL)
     ** @return pointer to the last node of the list of siblings (NULL if 'node' is NULL)
     */
    static DSRTreeNode *setParentNode(DSRTreeNode *node,
                                      DSRTreeNode *parent,
                                      size_t &count);

    /// pointer to the root tree node
    T *RootNode;
};


/*------------------*
 *  implementation  *
 *------------------*/

template<typename T>
DSRTree<T>::DSRTree()
  : DSRTreeNodeCursor<T>(),
    RootNode(NULL)
{
}


template<typename T>
DSRTree<T>::DSRTree(const DSRTree<T> &tree)
  : DSRTreeNodeCursor<T>(),
    RootNode(NULL)
{
    if (!tree.isEmpty())
    {
        E_AddMode addMode = AM_afterCurrent;
        T *newNode = NULL;
        T *nodeCursor = tree.getRoot();
        OFStack<T *> nodeCursorStack;
        /* perform a "deep search", just like DSRTreeNodeCursor<>::iterate() */
        while (nodeCursor != NULL)
        {
            /* clone current node and add it to the tree */
            if (addNode(newNode = nodeCursor->clone(), addMode) == 0)
            {
                /* failed to add node, so delete it and exit the loop */
                delete newNode;
                break;
            }
            /* then goto to the next node to be copied */
            if (nodeCursor->Down != NULL)
            {
                /* go one level down to the first child node */
                nodeCursorStack.push(nodeCursor);
                nodeCursor = nodeCursor->getDown();
                addMode = AM_belowCurrent;
            }
            else if (nodeCursor->Next != NULL)
            {
                /* proceed with the following sibling */
                nodeCursor = nodeCursor->getNext();
                addMode = AM_afterCurrent;
            } else {
                /* check whether there are any siblings on higher levels */
                do {
                    if (!nodeCursorStack.empty())
                    {
                        nodeCursor = nodeCursorStack.top();
                        nodeCursorStack.pop();
                        this->goUp();
                    } else
                        nodeCursor = NULL;
                } while ((nodeCursor != NULL) && (nodeCursor->Next == NULL));
                if (nodeCursor != NULL)
                {
                    nodeCursor = nodeCursor->getNext();
                    addMode = AM_afterCurrent;
                }
            }
        }
        /* initialize the cursor */
        gotoRoot();
    }
}


template<typename T>
DSRTree<T>::DSRTree(T *rootNode)
  : DSRTreeNodeCursor<T>(),
    RootNode(rootNode)
{
    /* initialize the cursor */
    gotoRoot();
}


template<typename T>
DSRTree<T>::DSRTree(const DSRTreeNodeCursor<T> &startCursor,
                    NodeID stopAfterNodeID)
  : DSRTreeNodeCursor<T>(),
    RootNode(NULL)
{
    T *nodeCursor = startCursor.getNode();
    /* since we start from a particular node, we need to check it first */
    if (nodeCursor != NULL)
    {
        E_AddMode addMode = AM_afterCurrent;
        T *newNode = NULL;
        OFStack<T *> nodeCursorStack;
        /* use current node if none was specified */
        if (stopAfterNodeID == 0)
            stopAfterNodeID = nodeCursor->getIdent();
        /* perform a "deep search", just like DSRTreeNodeCursor<>::iterate() */
        while (nodeCursor != NULL)
        {
            /* clone current node and add it to the tree */
            if (addNode(newNode = nodeCursor->clone(), addMode) == 0)
            {
                /* failed to add node, so delete it and exit the loop */
                delete newNode;
                break;
            }
            /* then goto to the next node to be copied */
            if (nodeCursor->Down != NULL)
            {
                /* go one level down to the first child node */
                nodeCursorStack.push(nodeCursor);
                nodeCursor = nodeCursor->getDown();
                addMode = AM_belowCurrent;
            }
            else if (nodeCursor->Next != NULL)
            {
                /* check whether the last node has been processed */
                if (nodeCursor->getIdent() == stopAfterNodeID)
                {
                    /* exit the loop */
                    nodeCursor = NULL;
                } else {
                    /* proceed with the following sibling */
                    nodeCursor = nodeCursor->getNext();
                    addMode = AM_afterCurrent;
                }
            } else {
                /* check whether there are any siblings on higher levels */
                do {
                    if (!nodeCursorStack.empty())
                    {
                        nodeCursor = nodeCursorStack.top();
                        nodeCursorStack.pop();
                        this->goUp();
                        /* check whether the last node has been processed */
                        if ((nodeCursor != NULL) && (nodeCursor->getIdent() == stopAfterNodeID))
                        {
                            /* exit the loop */
                            nodeCursor = NULL;
                        }
                    } else
                        nodeCursor = NULL;
                } while ((nodeCursor != NULL) && (nodeCursor->Next == NULL));
                if (nodeCursor != NULL)
                {
                    nodeCursor = nodeCursor->getNext();
                    addMode = AM_afterCurrent;
                }
            }
        }
        /* initialize the cursor */
        gotoRoot();
    }
}


template<typename T>
DSRTree<T>::~DSRTree()
{
    clear();
}


template<typename T>
DSRTree<T> &DSRTree<T>::operator=(DSRTree<T> tree)
{
    /* by-value parameter serves as a temporary */
    swap(tree);
    return *this;
}


template<typename T>
void DSRTree<T>::clear()
{
    if (gotoRoot())
    {
        NodeID nodeID = 0;
        /* there might be more than one node at top-level */
        do {
            /* so delete them all */
            nodeID = removeNode();
        } while (nodeID > 0);
    }
}


template<typename T>
void DSRTree<T>::clearAnnotations()
{
    DSRTreeNodeCursor<T> cursor(RootNode);
    if (cursor.isValid())
    {
        /* iterate over all nodes */
        do {
            cursor.getNode()->clearAnnotation();
        } while (cursor.iterate());
    }
}


template<typename T>
OFBool DSRTree<T>::isEmpty() const
{
    return (RootNode == NULL);
}


template<typename T>
size_t DSRTree<T>::countNodes() const
{
    size_t count = 0;
    DSRTreeNodeCursor<T> cursor(RootNode);
    if (cursor.isValid())
    {
        /* iterate over all nodes */
        do {
            ++count;
        } while (cursor.iterate());
    }
    return count;
}


template<typename T>
DSRTypes::NodeID DSRTree<T>::getNextNodeID() const
{
    /* the ID of the next node depends on the global node counter (shared by all trees) */
    return DSRTreeNode::getNextNodeID();
}


template<typename T>
DSRTypes::NodeID DSRTree<T>::gotoRoot()
{
    return this->setCursor(RootNode);
}


template<typename T>
DSRTypes::NodeID DSRTree<T>::gotoNode(const NodeID searchID,
                                      const OFBool startFromRoot)
{
    NodeID nodeID = 0;
    if (searchID > 0)
    {
        if (startFromRoot)
            gotoRoot();
        /* call the real function */
        nodeID = DSRTreeNodeCursor<T>::gotoNode(searchID);
    }
    return nodeID;
}


template<typename T>
DSRTypes::NodeID DSRTree<T>::gotoNode(const OFString &reference,
                                      const OFBool startFromRoot)
{
    NodeID nodeID = 0;
    if (!reference.empty())
    {
        if (startFromRoot)
            gotoRoot();
        /* call the real function */
        nodeID = DSRTreeNodeCursor<T>::gotoNode(reference);
    }
    return nodeID;
}


template<typename T>
DSRTypes::NodeID DSRTree<T>::gotoNode(const DSRTreeNodeAnnotation &annotation,
                                      const OFBool startFromRoot)
{
    NodeID nodeID = 0;
    if (!annotation.isEmpty())
    {
        if (startFromRoot)
            gotoRoot();
        /* call the real function */
        nodeID = DSRTreeNodeCursor<T>::gotoNode(annotation);
    }
    return nodeID;
}


template<typename T>
DSRTypes::NodeID DSRTree<T>::gotoNode(const T &nodeValue,
                                      const OFBool startFromRoot)
{
    if (startFromRoot)
        gotoRoot();
    /* call the real function */
    return DSRTreeNodeCursor<T>::gotoNode(nodeValue);
}


template<typename T>
DSRTypes::NodeID DSRTree<T>::addNode(T *node,
                                     const E_AddMode addMode)
{
    NodeID nodeID = 0;
    /* make sure that 'node' points to a single node or to the "root" of a subtree,
       and that the node has a valid identifier */
    if ((node != NULL) && (node->Prev == NULL) && node->hasValidNodeID())
    {
        if (this->NodeCursor != NULL)
        {
            DSRTreeNode *lastNode = node;
            size_t count = 0;
            /* update references based on 'addMode' */
            switch (addMode)
            {
                case AM_afterCurrent:
                    node->Prev = this->NodeCursor;
                    /* set parent node and goto last node (sibling), if any */
                    lastNode = setParentNode(node, this->NodeCursor->Up, count);
                    lastNode->Next = this->NodeCursor->Next;
                    /* connect to next node or update last child of parent node (if any) */
                    if (this->NodeCursor->Next != NULL)
                        (this->NodeCursor->Next)->Prev = lastNode;
                    else if (this->NodeCursor->Up != NULL)
                        (this->NodeCursor->Up)->Last = lastNode;
                    /* connect to current node */
                    this->NodeCursor->Next = node;
                    /* update number of child nodes of parent node (if any) */
                    if (this->NodeCursor->Up != NULL)
                        (this->NodeCursor->Up)->ChildCount += count;
                    ++this->Position;
                    break;
                case AM_beforeCurrent:
                    node->Prev = this->NodeCursor->Prev;
                    /* set parent node and goto last node (sibling), if any */
                    lastNode = setParentNode(node, this->NodeCursor->Up, count);
                    lastNode->Next = this->NodeCursor;
                    /* connect to previous node or to parent node (if any) */
                    if (this->NodeCursor->Prev != NULL)
                        (this->NodeCursor->Prev)->Next = node;
                    else if (this->NodeCursor->Up != NULL)
                        (this->NodeCursor->Up)->Down = node;
                    /* connect to current node */
                    this->NodeCursor->Prev = lastNode;
                    /* update number of child nodes of parent node (if any) */
                    if (this->NodeCursor->Up != NULL)
                        (this->NodeCursor->Up)->ChildCount += count;
                    /* check whether root node has been replaced */
                    if (this->NodeCursor == this->RootNode)
                        this->RootNode = node;
                    break;
                case AM_belowCurrent:
                    /* set parent node (for all siblings) and goto last node (sibling), if any */
                    lastNode = setParentNode(node, this->NodeCursor, count);
                    /* store old position */
                    this->Position.goDown();
                    this->NodeCursorStack.push(this->NodeCursor);
                    /* parent node has already child nodes */
                    if (this->NodeCursor->Down != NULL)
                    {
                        /* should never happen, but ... */
                        if (this->NodeCursor->Last == NULL)
                        {
                            DCMSR_DEBUG("INTERNAL ERROR: DSRTree<>::addNode() found no pointer to last child node, determining it again");
                            this->NodeCursor->Last = setParentNode(this->NodeCursor->Down, this->NodeCursor, this->NodeCursor->ChildCount);
                        }
                        /* connect to last child */
                        (this->NodeCursor->Last)->Next = node;
                        node->Prev = this->NodeCursor->Last;
                        /* the new node follows the existing child nodes */
                        this->Position += this->NodeCursor->ChildCount;
                    } else
                        this->NodeCursor->Down = node;
                    /* update last child and number of child nodes */
                    this->NodeCursor->Last = lastNode;
                    this->NodeCursor->ChildCount += count;
                    break;
                case AM_belowCurrentBeforeFirstChild:
                    /* set parent node and goto last node (sibling), if any */
                    lastNode = setParentNode(node, this->NodeCursor, count);
                    /* store old position */
                    this->Position.goDown();
                    this->NodeCursorStack.push(this->NodeCursor);
                    /* parent node has already child nodes */
                    if (this->NodeCursor->Down != NULL)
                    {
                        /* connect to (current) first child */
                        lastNode->Next = this->NodeCursor->Down;
                        (this->NodeCursor->Down)->Prev = lastNode;
                    } else {
                        /* no child nodes so far, so this is also the last child */
                        this->NodeCursor->Last = lastNode;
                    }
                    this->NodeCursor->Down = node;
                    /* update number of child nodes */
                    this->NodeCursor->ChildCount += count;
                    break;
            }
            this->NodeCursor = node;
            nodeID = node->getIdent();
        } else if (this->RootNode == NULL) {
            /* originally, the tree was empty */
            this->RootNode = this->NodeCursor = node;
            this->Position.initialize();
            nodeID = node->getIdent();
        }
        /* otherwise, the cursor is invalid but the tree is not empty (e.g. after a failed
           search), so the node is not added */
    }
    return nodeID;
}


template<typename T>
DSRTypes::NodeID DSRTree<T>::replaceNode(T *node)
{
    NodeID nodeID = 0;
    /* make sure that 'node' points to a single node or to the "root" of a subtree,
       and that the node has a valid identifier */
    if ((node != NULL) && (node->Prev == NULL) && node->hasValidNodeID())
    {
        if (this->NodeCursor != NULL)
        {
            /* connect to previous node */
            if (this->NodeCursor->Prev != NULL)
            {
                (this->NodeCursor->Prev)->Next = node;
                node->Prev = this->NodeCursor->Prev;
                /* remove reference to former sibling */
                this->NodeCursor->Prev = NULL;
            } else {
                /* is there any direct parent node? */
                if (this->NodeCursor->Up != NULL)
                    (this->NodeCursor->Up)->Down = node;
            }
            /* set parent node and goto last node (sibling), if any */
            size_t count = 0;
            DSRTreeNode *lastNode = setParentNode(node, this->NodeCursor->Up, count);
            /* connect to next node */
            if (this->NodeCursor->Next != NULL)
            {
                (this->NodeCursor->Next)->Prev = lastNode;
                lastNode->Next = this->NodeCursor->Next;
                /* remove reference to former sibling */
                this->NodeCursor->Next = NULL;
            } else {
                /* update last child of parent node (if any) */
                if (this->NodeCursor->Up != NULL)
                    (this->NodeCursor->Up)->Last = lastNode;
            }
            /* update number of child nodes of parent node (if any) */
            if (this->NodeCursor->Up != NULL)
                (this->NodeCursor->Up)->ChildCount += count - 1;
            /* check whether root node has been replaced */
            if (this->NodeCursor == this->RootNode)
                this->RootNode = node;
            /* remove reference to former parent node, since the old node becomes the root
               of the temporary tree that is used to delete it (see below) */
            this->NodeCursor->Up = NULL;
            /* free memory of old (now replaced) node */
            deleteTreeFromRootNode(this->NodeCursor);
            /* set cursor to new node */
            this->NodeCursor = node;
            nodeID = node->getIdent();
        }
    }
    return nodeID;
}


template<typename T>
T *DSRTree<T>::extractNode()
{
    T *cursor = this->NodeCursor;
    /* extract current node (incl. subtree) from tree */
    if (cursor != NULL)
    {
        /* update number of child nodes of parent node (if any) */
        if (cursor->Up != NULL)
            --(cursor->Up)->ChildCount;
        /* are there any siblings? */
        if ((cursor->Prev != NULL) || (cursor->Next != NULL))
        {
            /* connect to previous node */
            if (cursor->Prev != NULL)
                (cursor->Prev)->Next = cursor->Next;
            else
            {
                /* is there any direct parent node? */
                if (cursor->Up != NULL)
                    (cursor->Up)->Down = cursor->Next;
            }
            /* connect to next node */
            if (cursor->Next != NULL)
            {
                (cursor->Next)->Prev = cursor->Prev;
                if (this->NodeCursor == this->RootNode)
                    this->RootNode = cursor->getNext();     // old root node deleted
                this->NodeCursor = cursor->getNext();
            } else {
                /* previous node is now the last child of the parent node (if any) */
                if (cursor->Up != NULL)
                    (cursor->Up)->Last = cursor->Prev;
                /* set cursor to previous node since there is no next node */
                this->NodeCursor = cursor->getPrev();
                --this->Position;
            }
        } else {
            /* no siblings: remove references from parent node (if any) */
            if (cursor->Up != NULL)
            {
                (cursor->Up)->Down = NULL;
                (cursor->Up)->Last = NULL;
            }
            /* set cursor to parent node (if known) */
            if (!this->NodeCursorStack.empty())
            {
                this->NodeCursor = this->NodeCursorStack.top();
                this->NodeCursorStack.pop();
                this->Position.goUp();
            } else {
                this->NodeCursor = NULL;
                this->Position.clear();
            }
            /* check whether root node has been extracted */
            if (cursor == this->RootNode)
                this->RootNode = NULL;                      // tree is now empty
        }
        /* remove references to former siblings and parent node */
        cursor->Prev = NULL;
        cursor->Next = NULL;
        cursor->Up = NULL;
    }
    return cursor;
}


template<typename T>
T *DSRTree<T>::getAndRemoveRootNode()
{
    T *root = RootNode;
    /* "forget" reference to root node */
    RootNode = NULL;
    /* also reset the cursor, since it might point to a node of the "removed" tree */
    DSRTreeNodeCursor<T>::clear();
    return root;
}


template<typename T>
DSRTypes::NodeID DSRTree<T>::removeNode()
{
    NodeID nodeID = 0;
    /* extract current node (incl. subtree) from tree */
    T *cursor = extractNode();
    if (cursor != NULL)
    {
        /* delete all nodes from extracted subtree */
        /* (could also use the "new" DSRTreeNodeCursor class) */
        T *delNode = NULL;
        OFStack<T *> cursorStack;
        while (cursor != NULL)
        {
            delNode = cursor;
            if (cursor->Down != NULL)
            {
                if (cursor->Next != NULL)
                    cursorStack.push(cursor->getNext());
                cursor = cursor->getDown();
            }
            else if (cursor->Next != NULL)
                cursor = cursor->getNext();
            else if (!cursorStack.empty())
            {
                cursor = cursorStack.top();
                cursorStack.pop();
            } else
                cursor = NULL;
            delete delNode;
        }
        /* return identifier of (new) current node */
        if (this->NodeCursor != NULL)
            nodeID = this->NodeCursor->getIdent();
    }
    return nodeID;
}


template<typename T>
DSRTree<T> *DSRTree<T>::extractSubTree()
{
    DSRTree<T> *tree = NULL;
    /* extract current node from tree and create a new tree object (with this root) */
    T *node = extractNode();
    if (node != NULL)
        tree = new DSRTree<T>(node);
    return tree;
}


template<typename T>
DSRTree<T> *DSRTree<T>::cloneSubTree(const NodeID stopAfterNodeID) const
{
    /* create a copy of the specified subtree */
    return new DSRTree<T>(this->NodeCursor, stopAfterNodeID);
}


// protected methods

template<typename T>
void DSRTree<T>::swap(DSRTree<T> &tree)
{
    /* swap inherited node cursor */
    DSRTreeNodeCursor<T>::swap(tree);
    /* swap pointer to the root tree node */
    OFswap(RootNode, tree.RootNode);
}


template<typename T>
T *DSRTree<T>::getRoot() const
{
    return RootNode;
}


template<typename T>
void DSRTree<T>::deleteTreeFromRootNode(T *rootNode)
{
    /* create a temporary tree object from the given node, */
    /* the content will be deleted during destruction */
    DSRTree<T> tree(rootNode);
}


// private methods

template<typename T>
DSRTreeNode *DSRTree<T>::setParentNode(DSRTreeNode *node,
                                      DSRTreeNode *parent,
                                      size_t &count)
{
    DSRTreeNode *lastNode = node;
    count = 0;
    /* set parent node for the given node and all its following siblings */
    while (node != NULL)
    {
        node->Up = parent;
        lastNode = node;
        node = node->Next;
        ++count;
    }
    return lastNode;
}


#endif
