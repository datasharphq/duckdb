//===----------------------------------------------------------------------===//
//                         DuckDB
//
// duckdb/planner/operator/logical_tag.hpp
//
//
//===----------------------------------------------------------------------===//

#pragma once

#include "duckdb/parser/qualified_name.hpp"
#include "duckdb/parser/statement/tag_statement.hpp"
#include "duckdb/planner/logical_operator.hpp"

namespace duckdb {

//! ALTER TABLE <table> ... TAG: create, replace or drop a named snapshot of a
//! table. The engine consuming the plan changes the tag; DuckDB itself only
//! binds the statement, so this operator has no physical counterpart.
class LogicalTag : public LogicalOperator {
public:
	static constexpr const LogicalOperatorType TYPE = LogicalOperatorType::LOGICAL_TAG;

public:
	explicit LogicalTag(const TagStatement &stmt)
	    : LogicalOperator(LogicalOperatorType::LOGICAL_TAG), table(stmt.table), action(stmt.action), tag(stmt.tag),
	      has_snapshot_id(stmt.has_snapshot_id), snapshot_id(stmt.snapshot_id), has_retain(stmt.has_retain),
	      retain_ms(stmt.retain_ms) {
	}

	//! The table the tag belongs to; absent catalog/schema parts are empty strings.
	QualifiedName table;
	TagAction action;
	//! The tag's name.
	string tag;
	//! AS OF VERSION: whether a snapshot was named, and its id.
	bool has_snapshot_id;
	int64_t snapshot_id;
	//! RETAIN: whether a retention was given, and its length in milliseconds.
	bool has_retain;
	int64_t retain_ms;

public:
	idx_t EstimateCardinality(ClientContext &context) override {
		return 1;
	}

protected:
	void ResolveTypes() override {
		types.emplace_back(LogicalType::BOOLEAN);
	}
};

} // namespace duckdb
