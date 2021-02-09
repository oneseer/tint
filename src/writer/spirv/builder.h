// Copyright 2020 The Tint Authors.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#ifndef SRC_WRITER_SPIRV_BUILDER_H_
#define SRC_WRITER_SPIRV_BUILDER_H_

#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "spirv/unified1/spirv.h"
#include "src/ast/array_accessor_expression.h"
#include "src/ast/assignment_statement.h"
#include "src/ast/binary_expression.h"
#include "src/ast/bitcast_expression.h"
#include "src/ast/break_statement.h"
#include "src/ast/builtin.h"
#include "src/ast/call_expression.h"
#include "src/ast/continue_statement.h"
#include "src/ast/discard_statement.h"
#include "src/ast/else_statement.h"
#include "src/ast/identifier_expression.h"
#include "src/ast/if_statement.h"
#include "src/ast/literal.h"
#include "src/ast/loop_statement.h"
#include "src/ast/member_accessor_expression.h"
#include "src/ast/return_statement.h"
#include "src/ast/struct_member.h"
#include "src/ast/switch_statement.h"
#include "src/ast/type_constructor_expression.h"
#include "src/ast/unary_op_expression.h"
#include "src/ast/variable_decl_statement.h"
#include "src/program_builder.h"
#include "src/scope_stack.h"
#include "src/type/access_control_type.h"
#include "src/type/array_type.h"
#include "src/type/matrix_type.h"
#include "src/type/pointer_type.h"
#include "src/type/storage_texture_type.h"
#include "src/type/struct_type.h"
#include "src/type/type_manager.h"
#include "src/type/vector_type.h"
#include "src/writer/spirv/function.h"
#include "src/writer/spirv/instruction.h"

namespace tint {

// Forward declarations
namespace semantic {
class Call;
}  // namespace semantic

namespace writer {
namespace spirv {

/// Builder class to create SPIR-V instructions from a module.
class Builder {
 public:
  /// Contains information for generating nested WGSL accessor expressions, both
  /// MemberAccessor and ArrayAccessor. In SPIR-V, these will map to both
  /// pointer-based expressions and composite value decompositions.
  ///
  /// An AccessorInfo gets instantiated for every chain of member and array
  /// accessor expression. SPIR-V supports multiple inner-elements of a
  /// composite type to be decomposed with a single instruction using multiple
  /// indices. SPIR-V defines two kinds of operations for such "chain accesses":
  ///
  ///  * OpCompositeExtract, which consumes a value and static indices defined
  ///    with literals and returns result value.
  ///
  ///  * OpAccessChain, which consumes a pointer and dynamic indices and
  ///    returns a pointer to the result.
  ///
  /// Depending on the number of accessors, an AccessorInfo may instantiate one
  /// or more AccessorInfo::Chain objects to keep track of indices for accessors
  /// in a chain.
  ///
  /// Examples:
  ///
  ///   // 1. The root is a pointer. Creates one AccessorInfo with one
  ///   // AccessorInfo::Chain with IndexKind::kDynamic.
  ///   var m : mat2x2<f32> = ...;
  ///   m[0][0];  // Use OpAccessChain despite literal indices.
  ///
  ///   // 2. The root is not a pointer. Creates one AccessorInfo with one
  ///   // AccessorInfo::Chain with IndexKind::kStatic.
  ///   const m : mat2x2<f32> = ...;
  ///   m[0][0];  // Use OpCompositeExtract
  ///
  ///   // 3. The root is not a pointer but an index is determined at runtime.
  ///   // Creates one AccessorInfo with one AccessorInfo::Chain with
  ///   // IndexKind::kDynamic.
  ///   const m : mat2x2<f32> = ...;
  ///   m[0][i];  // First store `m` in a temporary pointer variable, then
  ///             // use OpAccessChain
  ///
  ///   // 4. The root is a vector value with a runtime index. Creates one
  ///   // AccessorInfo with kind_of_next_index_sequence() set to
  ///   // IndexKind::kDynamic but instantiates no AccessorInfo::Chain.
  ///   const v : vec2<f32> = ...;
  ///   v[i];  // Use OpVectorExtractDynamic
  ///
  ///   // 5. The root is a vector pointer with a runtime index. Creates one
  ///   // AccessorInfo with one AccessorInfo::Chain with IndexKind::kDynamic.
  ///   var v : vec2<f32> = ...;
  ///   v[i];  // Use OpAccessChain
  ///
  ///   // 6. A multi-element swizzle interrupts a chain. Creates one
  ///   // AccessorInfo with one AccessorInfo::Chain with IndexKind::kStatic.
  ///   // Following the multi-element swizzle, kind_of_next_index_sequence()
  ///   // will be set to IndexKind::kDynamic but no new AccessorInfo::Chain
  ///   // will be instantiated.
  ///   const a : array<mat2x2<f32>, N> = ...;
  ///   a[0][0].yx[i];  // OpCompositeExtract a vector, use OpVectorShuffle,
  ///                   // then use OpVectorExtractDynamic on the vector.
  ///
  ///   // 7. A multi-element swizzle in a chain with a pointer root. Creates
  ///   // one AccessorInfo with one AccessorInfo::Chain with
  ///   // IndexKind::kDynamic Following the multi-element swizzle,
  ///   // kind_of_next_index_sequence() will be set to IndexKind::kDynamic but
  ///   // no new AccessorInfo::Chain will be instantiated.
  ///   var a : array<mat2x2<f32>, N> = ...;
  ///   a[0][0].yx[i];  // OpAccessChain a vector pointer, OpLoad the vector
  ///                   // value use OpVectorShuffle, then use
  ///                   // OpVectorExtractDynamic on the vector.
  ///
  ///   // 8. A multi-element swizzle in a chain with a pointer root. Creates
  ///   // one AccessorInfo with one AccessorInfo::Chain with
  ///   // IndexKind::kDynamic Following the multi-element swizzle, an
  ///   // AccessorInfo::Chain will get instantiated with IndexKind::kStatic.
  ///   var a : array<mat2x2<f32>, N> = ...;
  ///   a[0][0].yx[0];  // OpAccessChain a vector pointer, OpLoad the vector
  ///                   // value use OpVectorShuffle, then use
  ///                   // OpCompositeExtract on the vector.
  ///
  ///   // 9. A single-element swizzle in a chain with all literal indices.
  ///   // Creates one AccessorInfo with one AccessorInfo::Chain with
  ///   // IndexKind::kStatic.
  ///   const a : array<mat2x2<f32>, N> = ...;
  ///   a[0][0].x;  // Use OpCompositeExtract
  class AccessorInfo {
   public:
    AccessorInfo(Builder* builder, uint32_t source_id, type::Type* source_type);
    ~AccessorInfo();

    /// IndexKind determines which operation needs to be used when decomposing a
    /// composite value purely based on the kind of indices. SPIR-V instructions
    /// such as OpCompositeExtract that use literal indices are indicated by
    /// `IndexKind::kStatic`. Other SPIR-V instructions like OpAccessChain can
    /// use runtime-computed indices, and are indicated by
    /// `IndexKind::kDynamic`. This distinction does not apply when the root
    /// expression of a chain accessor has a pointer type where OpAccessChain is
    /// always used regardless of the index kind.
    ///
    /// An IndexKind is calculated by Builder for a given accessor chain only
    /// until the next multi-element vector swizzle, which requires a vector to
    /// be passed by value to OpVectorShuffle. Builder will treat such cases as
    /// multiple chains (see examples below).
    ///
    /// There is special treatment when accessing a single component of a Vector
    /// value that is not already part of a multi-component chain using
    /// IndexKind::kDynamic, which can use OpVectorExtractDynamic in SPIR-V.
    enum class IndexKind {
      kStatic,
      kDynamic,
    };

    /// Represents a currently active chain operation that can be accessed
    struct Chain {
      explicit Chain(IndexKind k);
      ~Chain();

      const IndexKind kind;
      std::vector<uint32_t> indices;
    };

    /// The ID of the chain source. The chain source may change as we
    /// evaluate the access chain. The chain source always points to the ID
    /// which we will use to evaluate the current set of accessors. This may be
    /// the original variable, or may be an intermediary if we had to evaluate
    /// the access chain early (in the case of a swizzle of an access chain).
    ///
    /// @returns the SPIR-V ID that refers to the source/root value of the chain
    /// accessors.
    uint32_t source_id() const { return source_id_; }

    /// The type of the current chain source. This type matches the deduced
    /// result_type of the current source defined above.
    ///
    /// @returns the deduced type of the chain source expression.
    type::Type* current_type() const { return current_type_; }

    /// @returns the expected type of the next access chain based on
    /// indices. This value is calculated and assigned by the owning Builder for
    /// every accessor sequence until the next multi-element swizzle, if any.
    ///
    /// Examples:
    ///   var a: array<mat2x2<f32>,10> = ...;
    ///   a[0];          // IndexKind::kStatic
    ///   a[0][1].x;     // IndexKind::kStatic
    ///   a[i];          // IndexKind::kDynamic
    ///   a[0][1][i];    // IndexKind::kDynamic
    ///   a[0][1].yx[i]; // First IndexKind::kStatic, later IndexKind::kDynamic.
    IndexKind kind_of_next_index_sequence() const {
      return kind_of_next_index_sequence_;
    }
    void set_kind_of_next_index_sequence(IndexKind t) {
      kind_of_next_index_sequence_ = t;
    }

    /// @returns true if currently processing an access chain.
    bool in_chain() const { return current_chain_ != nullptr; }

    /// @returns true if currently processing a dynamic (i.e. pointer) access
    /// chain.
    bool in_pointer_chain() const {
      return current_chain_ && current_chain_->kind == IndexKind::kDynamic;
    }

    /// @returns true if currently processing a static (i.e. by value) access
    /// chain.
    bool in_value_chain() const {
      return current_chain_ && current_chain_->kind == IndexKind::kStatic;
    }

    /// Assign a new source type and ID. This cannot be called while a chain is
    /// in progress.
    /// @param id the new source ID
    /// @param type the new source type
    void UpdateSource(uint32_t id, type::Type* type);

    /// Add a new index to the current chain and update the source type to the
    /// next type obtained by accessing `index`. When this returns, `source_id`
    /// will continue referring to the first value in the chain and differ
    /// from source_type() until the chain is emitted.
    //
    /// Add a new index to the current chain.
    ///
    /// @param index the index to apply. If the current chain is kStatic then
    /// the index is interpreted as a literal index value.  If the current chain
    /// is kDynamic then the index is the SPIR-V ID for the index value.
    /// TODO(armansito): Use the type system to enforce this?
    ///
    /// @param next the WGSL type that will result by starting with the
    /// source_id object, then applying all currently recorded indices, and then
    /// applying the new `index`.
    void AppendToChain(uint32_t index, type::Type* next);

    /// Instantiate a new Chain state for an expression with multiple accessors
    /// to decompose the value represented by `source_id()` using either
    /// OpAccessChain or OpCompositeExtract based on `index_kind`. `index_kind`
    /// is expected to be IndexKind::kDynamic if at least one of the accessors
    /// contains a runtime-determined index.
    ///
    /// 1. If `index_kind` is IndexKind::kDynamic and `current_type()` (i.e. the
    /// type determined for `source_id()` is NOT a pointer, then this method
    /// first stores the value of `source_id()` in a function-scope pointer.
    ///
    /// 2. If `current_type()` is a pointer, then the instantiated chain always
    /// has IndexKind::kDynamic, since we always use OpAccessChain when the
    /// source is a pointer.
    ///
    /// @param index_kind the kind of index that can be used for each accessor
    /// in the chain.
    /// @returns true if the chain state is initiated successfully. Returns
    /// false if it is necessary to generate a function-scope variable and an
    /// error occurs during its initialization.
    bool BeginChain(IndexKind index_kind);

    /// Terminate the current chain by either using OpAccessChain or
    /// OpCompositeExtract based on the IndexKind it was instantiated with,
    /// using `result` as the "result ID".
    ///
    /// @param result the SPIR-V Result ID that should be used with the chain
    /// access instruction.
    /// @returns false if an error occurs while generating the the chain access
    /// instruction and true on success.
    bool EndChain(Operand result);

   private:
    // The Builder that created and owns this instance.
    Builder* builder_;

    // The SPIR-V ID of the object at the base of the accessors. The chains
    // index into the referenced object.
    uint32_t source_id_;

    // The WGSL type of the object corresponding to starting at the source_id
    // object and applying the indices in all the chains recorded so far.
    type::Type* current_type_;

    IndexKind kind_of_next_index_sequence_;

    /// Contains information about the current chain sequence if more than one
    /// index can be accessed in a single instruction. If present, then the
    /// currently evaluated accessor should join the chain.
    std::unique_ptr<Chain> current_chain_;
  };

  /// Constructor
  /// @param program the program
  explicit Builder(const Program* program);
  ~Builder();

  /// Generates the SPIR-V instructions for the given program
  /// @returns true if the SPIR-V was successfully built
  bool Build();

  /// @returns the error string or blank if no error was reported.
  const std::string& error() const { return error_; }
  /// @returns true if the builder encountered an error
  bool has_error() const { return !error_.empty(); }

  /// @returns the number of uint32_t's needed to make up the results
  uint32_t total_size() const;

  /// @returns the id bound for this program
  uint32_t id_bound() const { return next_id_; }

  /// @returns the next id to be used
  uint32_t next_id() {
    auto id = next_id_;
    next_id_ += 1;
    return id;
  }

  /// Iterates over all the instructions in the correct order and calls the
  /// given callback
  /// @param cb the callback to execute
  void iterate(std::function<void(const Instruction&)> cb) const;

  /// Adds an instruction to the list of capabilities, if the capability
  /// hasn't already been added.
  /// @param cap the capability to set
  void push_capability(uint32_t cap);
  /// @returns the capabilities
  const InstructionList& capabilities() const { return capabilities_; }
  /// Adds an instruction to the extensions
  /// @param op the op to set
  /// @param operands the operands for the instruction
  void push_extension(spv::Op op, const OperandList& operands) {
    extensions_.push_back(Instruction{op, operands});
  }
  /// @returns the extensions
  const InstructionList& extensions() const { return extensions_; }
  /// Adds an instruction to the ext import
  /// @param op the op to set
  /// @param operands the operands for the instruction
  void push_ext_import(spv::Op op, const OperandList& operands) {
    ext_imports_.push_back(Instruction{op, operands});
  }
  /// @returns the ext imports
  const InstructionList& ext_imports() const { return ext_imports_; }
  /// Adds an instruction to the memory model
  /// @param op the op to set
  /// @param operands the operands for the instruction
  void push_memory_model(spv::Op op, const OperandList& operands) {
    memory_model_.push_back(Instruction{op, operands});
  }
  /// @returns the memory model
  const InstructionList& memory_model() const { return memory_model_; }
  /// Adds an instruction to the entry points
  /// @param op the op to set
  /// @param operands the operands for the instruction
  void push_entry_point(spv::Op op, const OperandList& operands) {
    entry_points_.push_back(Instruction{op, operands});
  }
  /// @returns the entry points
  const InstructionList& entry_points() const { return entry_points_; }
  /// Adds an instruction to the execution modes
  /// @param op the op to set
  /// @param operands the operands for the instruction
  void push_execution_mode(spv::Op op, const OperandList& operands) {
    execution_modes_.push_back(Instruction{op, operands});
  }
  /// @returns the execution modes
  const InstructionList& execution_modes() const { return execution_modes_; }
  /// Adds an instruction to the debug
  /// @param op the op to set
  /// @param operands the operands for the instruction
  void push_debug(spv::Op op, const OperandList& operands) {
    debug_.push_back(Instruction{op, operands});
  }
  /// @returns the debug instructions
  const InstructionList& debug() const { return debug_; }
  /// Adds an instruction to the types
  /// @param op the op to set
  /// @param operands the operands for the instruction
  void push_type(spv::Op op, const OperandList& operands) {
    types_.push_back(Instruction{op, operands});
  }
  /// @returns the type instructions
  const InstructionList& types() const { return types_; }
  /// Adds an instruction to the annotations
  /// @param op the op to set
  /// @param operands the operands for the instruction
  void push_annot(spv::Op op, const OperandList& operands) {
    annotations_.push_back(Instruction{op, operands});
  }
  /// @returns the annotations
  const InstructionList& annots() const { return annotations_; }

  /// Adds a function to the builder
  /// @param func the function to add
  void push_function(const Function& func) {
    functions_.push_back(func);
    current_label_id_ = func.label_id();
  }
  /// @returns the functions
  const std::vector<Function>& functions() const { return functions_; }
  /// Pushes an instruction to the current function. If we're outside
  /// a function then issue an internal error and return false.
  /// @param op the operation
  /// @param operands the operands
  /// @returns true if we succeeded
  bool push_function_inst(spv::Op op, const OperandList& operands);
  /// Pushes a variable to the current function
  /// @param operands the variable operands
  void push_function_var(const OperandList& operands) {
    assert(!functions_.empty());
    functions_.back().push_var(operands);
  }

  /// Converts a storage class to a SPIR-V storage class.
  /// @param klass the storage class to convert
  /// @returns the SPIR-V storage class or SpvStorageClassMax on error.
  SpvStorageClass ConvertStorageClass(ast::StorageClass klass) const;
  /// Converts a builtin to a SPIR-V builtin and pushes a capability if needed.
  /// @param builtin the builtin to convert
  /// @returns the SPIR-V builtin or SpvBuiltInMax on error.
  SpvBuiltIn ConvertBuiltin(ast::Builtin builtin);

  /// Generates a label for the given id. Emits an error and returns false if
  /// we're currently outside a function.
  /// @param id the id to use for the label
  /// @returns true on success.
  bool GenerateLabel(uint32_t id);
  /// Generates a uint32_t literal.
  /// @param val the value to generate
  /// @returns the ID of the generated literal
  uint32_t GenerateU32Literal(uint32_t val);
  /// Generates an assignment statement
  /// @param assign the statement to generate
  /// @returns true if the statement was successfully generated
  bool GenerateAssignStatement(ast::AssignmentStatement* assign);
  /// Generates a block statement
  /// @param stmt the statement to generate
  /// @returns true if the statement was successfully generated
  bool GenerateBlockStatement(const ast::BlockStatement* stmt);
  /// Generates a break statement
  /// @param stmt the statement to generate
  /// @returns true if the statement was successfully generated
  bool GenerateBreakStatement(ast::BreakStatement* stmt);
  /// Generates a continue statement
  /// @param stmt the statement to generate
  /// @returns true if the statement was successfully generated
  bool GenerateContinueStatement(ast::ContinueStatement* stmt);
  /// Generates a discard statement
  /// @param stmt the statement to generate
  /// @returns true if the statement was successfully generated
  bool GenerateDiscardStatement(ast::DiscardStatement* stmt);
  /// Generates an entry point instruction
  /// @param func the function
  /// @param id the id of the function
  /// @returns true if the instruction was generated, false otherwise
  bool GenerateEntryPoint(ast::Function* func, uint32_t id);
  /// Generates execution modes for an entry point
  /// @param func the function
  /// @param id the id of the function
  /// @returns false on failure
  bool GenerateExecutionModes(ast::Function* func, uint32_t id);
  /// Generates an expression
  /// @param expr the expression to generate
  /// @returns the resulting ID of the expression or 0 on error
  uint32_t GenerateExpression(ast::Expression* expr);
  /// Generates the instructions for a function
  /// @param func the function to generate
  /// @returns true if the instructions were generated
  bool GenerateFunction(ast::Function* func);
  /// Generates a function type if not already created
  /// @param func the function to generate for
  /// @returns the ID to use for the function type. Returns 0 on failure.
  uint32_t GenerateFunctionTypeIfNeeded(ast::Function* func);
  /// Generates access control annotations if needed
  /// @param type the type to generate for
  /// @param struct_id the struct id
  /// @param member_idx the member index
  void GenerateMemberAccessControlIfNeeded(type::Type* type,
                                           uint32_t struct_id,
                                           uint32_t member_idx);
  /// Generates a function variable
  /// @param var the variable
  /// @returns true if the variable was generated
  bool GenerateFunctionVariable(ast::Variable* var);
  /// Generates a global variable
  /// @param var the variable to generate
  /// @returns true if the variable is emited.
  bool GenerateGlobalVariable(ast::Variable* var);
  /// Generates an array accessor expression.
  ///
  /// For more information on accessors see the "Pointer evaluation" section of
  /// the WGSL specification.
  ///
  /// @param expr the expresssion to generate
  /// @returns the id of the expression or 0 on failure
  uint32_t GenerateAccessorExpression(ast::Expression* expr);
  /// Generates an array accessor
  /// @param expr the accessor to generate
  /// @param info the current accessor information
  /// @returns true if the accessor was generated successfully
  bool GenerateArrayAccessor(ast::ArrayAccessorExpression* expr,
                             AccessorInfo* info);
  /// Generates a member accessor
  /// @param expr the accessor to generate
  /// @param info the current accessor information
  /// @returns true if the accessor was generated successfully
  bool GenerateMemberAccessor(ast::MemberAccessorExpression* expr,
                              AccessorInfo* info);
  /// Generates an identifier expression
  /// @param expr the expresssion to generate
  /// @returns the id of the expression or 0 on failure
  uint32_t GenerateIdentifierExpression(ast::IdentifierExpression* expr);
  /// Generates a unary op expression
  /// @param expr the expression to generate
  /// @returns the id of the expression or 0 on failure
  uint32_t GenerateUnaryOpExpression(ast::UnaryOpExpression* expr);
  /// Generates an if statement
  /// @param stmt the statement to generate
  /// @returns true on success
  bool GenerateIfStatement(ast::IfStatement* stmt);
  /// Generates an import instruction
  void GenerateGLSLstd450Import();
  /// Generates a constructor expression
  /// @param var the variable generated for, nullptr if no variable associated.
  /// @param expr the expression to generate
  /// @param is_global_init set true if this is a global variable constructor
  /// @returns the ID of the expression or 0 on failure.
  uint32_t GenerateConstructorExpression(ast::Variable* var,
                                         ast::ConstructorExpression* expr,
                                         bool is_global_init);
  /// Generates a type constructor expression
  /// @param init the expression to generate
  /// @param is_global_init set true if this is a global variable constructor
  /// @returns the ID of the expression or 0 on failure.
  uint32_t GenerateTypeConstructorExpression(
      ast::TypeConstructorExpression* init,
      bool is_global_init);
  /// Generates a literal constant if needed
  /// @param var the variable generated for, nullptr if no variable associated.
  /// @param lit the literal to generate
  /// @returns the ID on success or 0 on failure
  uint32_t GenerateLiteralIfNeeded(ast::Variable* var, ast::Literal* lit);
  /// Generates a binary expression
  /// @param expr the expression to generate
  /// @returns the expression ID on success or 0 otherwise
  uint32_t GenerateBinaryExpression(ast::BinaryExpression* expr);
  /// Generates a bitcast expression
  /// @param expr the expression to generate
  /// @returns the expression ID on success or 0 otherwise
  uint32_t GenerateBitcastExpression(ast::BitcastExpression* expr);
  /// Generates a short circuting binary expression
  /// @param expr the expression to generate
  /// @returns teh expression ID on success or 0 otherwise
  uint32_t GenerateShortCircuitBinaryExpression(ast::BinaryExpression* expr);
  /// Generates a call expression
  /// @param expr the expression to generate
  /// @returns the expression ID on success or 0 otherwise
  uint32_t GenerateCallExpression(ast::CallExpression* expr);
  /// Generates an intrinsic call
  /// @param call the call expression
  /// @param intrinsic the semantic information for the intrinsic
  /// @returns the expression ID on success or 0 otherwise
  uint32_t GenerateIntrinsic(ast::CallExpression* call,
                             const semantic::Intrinsic* intrinsic);
  /// Generates a texture intrinsic call. Emits an error and returns false if
  /// we're currently outside a function.
  /// @param call the call expression
  /// @param intrinsic the semantic information for the texture intrinsic
  /// @param result_type result type operand of the texture instruction
  /// @param result_id result identifier operand of the texture instruction
  /// parameters
  /// @returns true on success
  bool GenerateTextureIntrinsic(ast::CallExpression* call,
                                const semantic::Intrinsic* intrinsic,
                                spirv::Operand result_type,
                                spirv::Operand result_id);
  /// Generates a sampled image
  /// @param texture_type the texture type
  /// @param texture_operand the texture operand
  /// @param sampler_operand the sampler operand
  /// @returns the expression ID
  uint32_t GenerateSampledImage(type::Type* texture_type,
                                Operand texture_operand,
                                Operand sampler_operand);
  /// Generates a cast or object copy for the expression result,
  /// or return the ID generated the expression if it is already
  /// of the right type.
  /// @param to_type the type we're casting too
  /// @param from_expr the expression to cast
  /// @returns the expression ID on success or 0 otherwise
  uint32_t GenerateCastOrCopyOrPassthrough(type::Type* to_type,
                                           ast::Expression* from_expr);
  /// Generates a loop statement
  /// @param stmt the statement to generate
  /// @returns true on successful generation
  bool GenerateLoopStatement(ast::LoopStatement* stmt);
  /// Generates a return statement
  /// @param stmt the statement to generate
  /// @returns true on success, false otherwise
  bool GenerateReturnStatement(ast::ReturnStatement* stmt);
  /// Generates a switch statement
  /// @param stmt the statement to generate
  /// @returns ture on success, false otherwise
  bool GenerateSwitchStatement(ast::SwitchStatement* stmt);
  /// Generates a conditional section merge block
  /// @param cond the condition
  /// @param true_body the statements making up the true block
  /// @param cur_else_idx the index of the current else statement to process
  /// @param else_stmts the list of all else statements
  /// @returns true on success, false on failure
  bool GenerateConditionalBlock(ast::Expression* cond,
                                const ast::BlockStatement* true_body,
                                size_t cur_else_idx,
                                const ast::ElseStatementList& else_stmts);
  /// Generates a statement
  /// @param stmt the statement to generate
  /// @returns true if the statement was generated
  bool GenerateStatement(ast::Statement* stmt);
  /// Geneates an OpLoad
  /// @param type the type to load
  /// @param id the variable id to load
  /// @returns the ID of the loaded value or `id` if type is not a pointer
  uint32_t GenerateLoadIfNeeded(type::Type* type, uint32_t id);
  /// Generates an OpStore. Emits an error and returns false if we're
  /// currently outside a function.
  /// @param to the ID to store too
  /// @param from the ID to store from
  /// @returns true on success
  bool GenerateStore(uint32_t to, uint32_t from);
  /// Generates a type if not already created
  /// @param type the type to create
  /// @returns the ID to use for the given type. Returns 0 on unknown type.
  uint32_t GenerateTypeIfNeeded(type::Type* type);
  /// Generates a texture type declaration
  /// @param texture the texture to generate
  /// @param result the result operand
  /// @returns true if the texture was successfully generated
  bool GenerateTextureType(type::Texture* texture, const Operand& result);
  /// Generates an array type declaration
  /// @param ary the array to generate
  /// @param result the result operand
  /// @returns true if the array was successfully generated
  bool GenerateArrayType(type::Array* ary, const Operand& result);
  /// Generates a matrix type declaration
  /// @param mat the matrix to generate
  /// @param result the result operand
  /// @returns true if the matrix was successfully generated
  bool GenerateMatrixType(type::Matrix* mat, const Operand& result);
  /// Generates a pointer type declaration
  /// @param ptr the pointer type to generate
  /// @param result the result operand
  /// @returns true if the pointer was successfully generated
  bool GeneratePointerType(type::Pointer* ptr, const Operand& result);
  /// Generates a vector type declaration
  /// @param struct_type the vector to generate
  /// @param access_control the access controls to assign to the struct
  /// @param result the result operand
  /// @returns true if the vector was successfully generated
  bool GenerateStructType(type::Struct* struct_type,
                          ast::AccessControl access_control,
                          const Operand& result);
  /// Generates a struct member
  /// @param struct_id the id of the parent structure
  /// @param idx the index of the member
  /// @param member the member to generate
  /// @returns the id of the struct member or 0 on error.
  uint32_t GenerateStructMember(uint32_t struct_id,
                                uint32_t idx,
                                ast::StructMember* member);
  /// Generates a variable declaration statement
  /// @param stmt the statement to generate
  /// @returns true on successfull generation
  bool GenerateVariableDeclStatement(ast::VariableDeclStatement* stmt);
  /// Generates a vector type declaration
  /// @param vec the vector to generate
  /// @param result the result operand
  /// @returns true if the vector was successfully generated
  bool GenerateVectorType(type::Vector* vec, const Operand& result);

  /// Converts AST image format to SPIR-V and pushes an appropriate capability.
  /// @param format AST image format type
  /// @returns SPIR-V image format type
  SpvImageFormat convert_image_format_to_spv(const type::ImageFormat format);

  /// Determines if the given type constructor is created from constant values
  /// @param expr the expression to check
  /// @param is_global_init if this is a global initializer
  /// @returns true if the constructor is constant
  bool is_constructor_const(ast::Expression* expr, bool is_global_init);

  /// Records the index type used to obtain the result identified by `id`
  /// following an accessor chain expression. OpAccessChain may require
  /// storing the source value in a temporary local variable (of pointer type)
  /// first; this function makes it possible to query if this is the case when
  /// this cannot be determined solely based on the AST and semantic
  /// type information.
  ///
  /// @param id The ID of the result of an accessor chain (see `AccessorInfo`
  ///  above)
  ///  @param type The index type used to obtain `id`
  void RecordChainResultType(uint32_t id, AccessorInfo::IndexKind type);

 private:
  /// @returns an Operand with a new result ID in it. Increments the next_id_
  /// automatically.
  Operand result_op();

  /// @returns the resolved type of the ast::Expression `expr`
  /// @param expr the expression
  type::Type* TypeOf(ast::Expression* expr) const {
    return builder_.TypeOf(expr);
  }

  /// Generates a function-scope pointer variable and stores the given
  /// `value_id` into the variable at the current point in the program. Returns
  /// the ID of the variable.
  ///
  /// Use this function if a value MUST be stored in local pointer before
  /// accessing it, which is necessary in certain cases (such as member access
  /// chains of temporary constructed values).
  ///
  /// @param value_type the type of the value of which we want to bind to a
  /// pointer.
  /// @param value_id ID of the value that should be stored in the pointer.
  /// @returns the ID of the new variable. Returns 0 on error.
  uint32_t GeneratePointerBinding(type::Type* value_type, uint32_t value_id);

  /// Helper function to generate a pointer type of the given value type if
  /// necessary.
  /// @param value_type the type to generate a pointer type for
  /// @returns ID of the generated pointer type
  uint32_t GeneratePointerTypeForValue(type::Type* value_type);

  /// Returns the index kind of the next sequence of accessors based on whether
  /// they can be represented with a compile-time literal index. All member
  /// accessor expressions (except vector swizzle) and integer literal indices
  /// are considered to be IndexKind::kStatic.
  ///
  /// Returns IndexKind::kDynamic if the value of at least one index in the
  /// sequence must be determined at runtime.
  ///
  /// Since a multi-element vector swizzle (which can be a part of a chain)
  /// requires the source vector by value it is possible for it to interrupt a
  /// sequence. Hence, this method only processes a sequence until the first
  /// multi-element swizzle, after which a new sequence is expected to begin.
  /// See Builder::GenerateMemberAccessor. (Note: this does not apply to a
  /// single-element swizzle, which can be accessed as part of an existing
  /// chain).
  ///
  /// @param iter iterator to the start of the accessor chain sequence
  /// @param end iterator to the end of the accessor chain sequence
  /// @return the IndexKind allowed for the given accessor chain sequence
  /// until the first multi-element swizzle.
  AccessorInfo::IndexKind KindOfNextIndexSequence(
      std::vector<ast::Expression*>::const_iterator iter,
      std::vector<ast::Expression*>::const_iterator end);

  ProgramBuilder builder_;
  std::string error_;
  uint32_t next_id_ = 1;
  uint32_t current_label_id_ = 0;
  InstructionList capabilities_;
  InstructionList extensions_;
  InstructionList ext_imports_;
  InstructionList memory_model_;
  InstructionList entry_points_;
  InstructionList execution_modes_;
  InstructionList debug_;
  InstructionList types_;
  InstructionList annotations_;
  std::vector<Function> functions_;

  std::unordered_map<std::string, uint32_t> import_name_to_id_;
  std::unordered_map<Symbol, uint32_t> func_symbol_to_id_;
  std::unordered_map<std::string, uint32_t> type_name_to_id_;
  std::unordered_map<std::string, uint32_t> const_to_id_;
  std::unordered_map<std::string, uint32_t>
      texture_type_name_to_sampled_image_type_id_;
  ScopeStack<uint32_t> scope_stack_;
  std::unordered_map<uint32_t, ast::Variable*> spirv_id_to_variable_;
  std::vector<uint32_t> merge_stack_;
  std::vector<uint32_t> continue_stack_;
  std::unordered_set<uint32_t> capability_set_;

  // Mapping from a variable ID (whose type is a pointer but is a value type
  // in the AST) to the IndexKind. This is typically for values that are
  // stored in a function-local pointer to use with OpAccessChain.
  std::unordered_map<uint32_t, AccessorInfo::IndexKind> chain_result_types_;
};

}  // namespace spirv
}  // namespace writer
}  // namespace tint

#endif  // SRC_WRITER_SPIRV_BUILDER_H_
