using Microsoft.EntityFrameworkCore;
using Worms.Server.Api.Endpoints;
using Worms.Server.Data.Context;
using Worms.Server.Data.Repositories.Implementations;
using Worms.Server.Data.Repositories.Interfaces;
using Worms.Server.Services.Implementations;
using Worms.Server.Services.Interfaces;

var builder = WebApplication.CreateBuilder(args);

builder.Services.AddDbContext<WormsDbContext>(options => options.UseSqlServer(
    builder.Configuration.GetConnectionString("WormsDb"),
    sql => sql.EnableRetryOnFailure(maxRetryCount: 5, maxRetryDelay: TimeSpan.FromSeconds(5), errorNumbersToAdd: null)));
builder.Services.AddScoped<IUserRepository, UserRepository>();
builder.Services.AddScoped<IAuthService, AuthService>();
builder.Services.AddEndpointsApiExplorer();
builder.Services.AddSwaggerGen();

var app = builder.Build();

app.UseExceptionHandler(errorApp => errorApp.Run(context =>
{
    context.Response.StatusCode = StatusCodes.Status503ServiceUnavailable;
    return Task.CompletedTask;
}));

if (app.Environment.IsDevelopment())
{
    app.UseSwagger();
    app.UseSwaggerUI();
}

using (var scope = app.Services.CreateScope())
{
    scope.ServiceProvider.GetRequiredService<WormsDbContext>().Database.Migrate();
}

app.MapAuthEndpoints();

app.Run();
