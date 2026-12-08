#include "main.h"

char* UnhashID(char* buffer, uint64_t id, const char* post) {
	size_t idx = 0;
	for (size_t i = 0; i < 8; i++) {
		char c = (id >> 56) & 0xFF;
		if (!c) continue;
		buffer[idx++] = c;
	}
	while (*post) buffer[idx++] = *post++;
	buffer[idx] = 0;
	return buffer;
}

Z3_ast Z3_GetLocX(Z3_context ctx, uint64_t id) {
	char buffer[16];
	UnhashID(buffer, id, "_x");
	Z3_symbol name = Z3_mk_string_symbol(ctx, buffer);
	Z3_sort int_sort = Z3_mk_int_sort(ctx);
	return Z3_mk_const(ctx, name, int_sort);
}

Z3_ast Z3_GetLocY(Z3_context ctx, uint64_t id) {
	char buffer[16];
	UnhashID(buffer, id, "_y");
	Z3_symbol name = Z3_mk_string_symbol(ctx, buffer);
	Z3_sort int_sort = Z3_mk_int_sort(ctx);
	return Z3_mk_const(ctx, name, int_sort);
}

// marks var = value
void MarkEquality(Z3_context ctx, Z3_solver solver, Z3_ast var, int val) {
	Z3_sort int_sort = Z3_mk_int_sort(ctx);
	Z3_ast value = Z3_mk_int(ctx, val, int_sort);
	Z3_solver_assert(ctx, solver, Z3_mk_eq(ctx, var, value));
}

// marks var = x + off
void MarkAdd(Z3_context ctx, Z3_solver solver, Z3_ast var, Z3_ast x, int off) {
	Z3_sort int_sort = Z3_mk_int_sort(ctx);
	Z3_ast offset = Z3_mk_int(ctx, off, int_sort);
	Z3_ast args[] = {x, offset};
	Z3_ast sum = Z3_mk_add(ctx, 2, args);
	Z3_solver_assert(ctx, solver, Z3_mk_eq(ctx, var, sum));
}

// marks var = (a + b) / 2 === 2 * var = a + b
void MarkBetween(Z3_context ctx, Z3_solver solver, Z3_ast var, Z3_ast a, Z3_ast b) {
	Z3_sort int_sort = Z3_mk_int_sort(ctx);
	Z3_ast two = Z3_mk_int(ctx, 2, int_sort);
	Z3_ast sum = Z3_mk_add(ctx, 2, (Z3_ast[]){a, b});
	Z3_ast dived = Z3_mk_div(ctx, sum, two);
	Z3_solver_assert(ctx, solver, Z3_mk_eq(ctx, var, dived));
}

void AddLocationsToCtx(Z3_context ctx, Z3_solver solver, const Location* locations, size_t len) {
	for (size_t i = 0; i < len; i++) {
		const Location* loc = locations + i;
		Z3_ast locX = Z3_GetLocX(ctx, loc->id);
		Z3_ast locY = Z3_GetLocY(ctx, loc->id);

		if (loc->type == LOC_ABSOLUTE) {
			MarkEquality(ctx, solver, locX, loc->offset.x);
			MarkEquality(ctx, solver, locY, loc->offset.y);
		} else if (loc->type == LOC_OFFSET) {
			Z3_ast otherX = Z3_GetLocX(ctx, loc->relA);
			MarkAdd(ctx, solver, locX, otherX, loc->offset.x);

			Z3_ast otherY = Z3_GetLocY(ctx, loc->relA);
			MarkAdd(ctx, solver, locY, otherY, loc->offset.y);
		} else if (loc->type == LOC_BETWEEN) {
			Z3_ast aX = Z3_GetLocX(ctx, loc->relA);
			Z3_ast bX = Z3_GetLocX(ctx, loc->relB);
			MarkBetween(ctx, solver, locX, aX, bX);

			Z3_ast aY = Z3_GetLocY(ctx, loc->relA);
			Z3_ast bY = Z3_GetLocY(ctx, loc->relB);
			MarkBetween(ctx, solver, locY, aY, bY);
		}

		Z3_lbool result = Z3_solver_check(ctx, solver);

		if (result == Z3_L_FALSE) {
			printf("Contradiction after location: ");
			PrintHash(loc->id);
			printf("\n");
			// break;
		}
	}

	Z3_lbool result = Z3_solver_check(ctx, solver);

	if (result == Z3_L_FALSE) {
		printf("Contradiction as fuck\n");
		// break;
	}
}

int main(void) {
	size_t count;
	Location* locations = CompletePart1(&count);

	// WIP : use z3

	// 1. Initialize Z3
	Z3_config config = Z3_mk_config();
	Z3_context ctx = Z3_mk_context(config);
	Z3_del_config(config);

	// 2. Create a solver
	Z3_solver solver = Z3_mk_solver(ctx);
	Z3_solver_inc_ref(ctx, solver);

	AddLocationsToCtx(ctx, solver, locations, count);

	// 5. Solve
	Z3_lbool result = Z3_solver_check(ctx, solver);

	if (result == Z3_L_TRUE) {
		// 6. Retrieve the model
		Z3_model model = Z3_solver_get_model(ctx, solver);
		Z3_model_inc_ref(ctx, model);

		// WIP: grab the values and print them
		int64_t shovelID = HashLocationID("SHOVEL", 6);

		Z3_ast shovelX = Z3_GetLocX(ctx, shovelID);
		Z3_ast shovelXval;
		Z3_model_eval(ctx, model, shovelX, Z3_L_TRUE, &shovelXval);

		Z3_ast shovelY = Z3_GetLocY(ctx, shovelID);
		Z3_ast shovelYval;
		Z3_model_eval(ctx, model, shovelY, Z3_L_TRUE, &shovelYval);

		printf("SHOVEL is at %s,%s", Z3_get_numeral_string(ctx, shovelXval), Z3_get_numeral_string(ctx, shovelYval));

		Z3_model_dec_ref(ctx, model);
	} else if (result == Z3_L_FALSE) {
		printf("No solution exists.\n");
	} else {
		printf("Solver returned unknown.\n");
	}

	// 7. Cleanup
	Z3_solver_dec_ref(ctx, solver);
	Z3_del_context(ctx);

	free(locations);
}