using Microsoft.EntityFrameworkCore;
using Worms.Server.Api.Endpoints;
using Worms.Server.Api.Match;
using Worms.Server.Data.Context;
using Worms.Server.Data.Repositories.Implementations;
using Worms.Server.Data.Repositories.Interfaces;
using Worms.Server.Services.Implementations;
using Worms.Server.Services.Interfaces;
using Worms.Server.Services.Models;

var builder = WebApplication.CreateBuilder(args);

builder.Services.Configure<MatchOptions>(builder.Configuration.GetSection(MatchOptions.SectionName));

builder.Services.AddDbContext<WormsDbContext>(options => options.UseSqlServer(
    builder.Configuration.GetConnectionString("WormsDb"),
    sql => sql.EnableRetryOnFailure(maxRetryCount: 5, maxRetryDelay: TimeSpan.FromSeconds(5), errorNumbersToAdd: null)));
builder.Services.AddScoped<IUserRepository, UserRepository>();
builder.Services.AddScoped<IMapRepository, MapRepository>();
builder.Services.AddScoped<IAuthService, AuthService>();
builder.Services.AddSingleton<ILobbyService, LobbyService>();
builder.Services.AddSingleton<InitialMatchStateBuilder>();
builder.Services.AddSingleton<ActiveMatchService>();
builder.Services.AddSingleton<IActiveMatchService>(sp => sp.GetRequiredService<ActiveMatchService>());
builder.Services.AddSingleton<MatchMessageHandler>();
builder.Services.AddSingleton<MatchTransport>();
builder.Services.AddSingleton<IMatchTransport>(sp => sp.GetRequiredService<MatchTransport>());
builder.Services.AddHostedService(sp => sp.GetRequiredService<MatchTransport>());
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
app.MapUserEndpoints();
app.MapMapEndpoints();
app.MapLobbyEndpoints();

app.Run();
