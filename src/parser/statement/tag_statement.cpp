#include "duckdb/parser/statement/tag_statement.hpp"

#include "duckdb/parser/keyword_helper.hpp"

namespace duckdb {

TagStatement::TagStatement(QualifiedName table_p, TagAction action_p, string tag_p)
    : SQLStatement(StatementType::TAG_STATEMENT), table(std::move(table_p)), action(action_p), tag(std::move(tag_p)) {
}

unique_ptr<SQLStatement> TagStatement::Copy() const {
	return unique_ptr<TagStatement>(new TagStatement(*this));
}

string TagStatement::ToString() const {
	string result = "ALTER TABLE " + table.ToString() + " ";
	switch (action) {
	case TagAction::CREATE:
		result += "CREATE TAG ";
		break;
	case TagAction::CREATE_IF_NOT_EXISTS:
		result += "CREATE TAG IF NOT EXISTS ";
		break;
	case TagAction::CREATE_OR_REPLACE:
		result += "CREATE OR REPLACE TAG ";
		break;
	case TagAction::REPLACE:
		result += "REPLACE TAG ";
		break;
	case TagAction::DROP:
		result += "DROP TAG ";
		break;
	case TagAction::DROP_IF_EXISTS:
		result += "DROP TAG IF EXISTS ";
		break;
	}
	result += KeywordHelper::WriteQuoted(tag, '\'');
	if (has_snapshot_id) {
		result += " AS OF VERSION " + std::to_string(snapshot_id);
	}
	if (has_retain) {
		result += " RETAIN " + std::to_string(retain_ms / 60000) + " MINUTES";
	}
	return result;
}

} // namespace duckdb
